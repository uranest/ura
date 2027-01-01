#include "./header.h"

// CODEGEN
Ucg *ucg_new(Type type) {
    Ucg *new = arena_alloc(1, sizeof(Ucg));
    new->type = type;
    new->file = ucg.file;
    new->line = ucg.line;
    return new;
}

Ucg *ucg_inst(Type type, char *name, Ucg *left, Ucg *right) {
    Ucg *new = ucg_new(type);
    new->name = name;
    new->left = left;
    new->right = right;
    bool is_call = type == FN_CALL && left && left->ret && left->ret->type != VOID;
    bool has_word = ucg_words[type] != NULL;
    bool is_other = includes(type, ARRAY_VALUE, FORMAT, CAST, ANY, NULL);
    bool cond0 = is_call || has_word || is_other;
    if (cond0)
        new->inst_index = ucg.numbers++;
    append(ucg.insts, new);
    return new;
}

//     a + b      ->   t2 = add t0, t1
//     a += b     ->   t1 = load a;  t2 = add t1, b;  assign a, t2
Ucg *ucg_op(Type type, Ucg *left, Ucg *right, bool is_uint) {
    if (base_op[type]) {
        Ucg *value = ucg_inst(DREF, NULL, left, NULL);
        right = ucg_op(base_op[type], value, right, is_uint);
        type = ASSIGN;
    }
    Ucg *new = ucg_inst(type, NULL, left, right);
    FLAG_PUT(new->flags, UCG_UINT, is_uint);
    return new;
}

Ucg *codegen_type_of(Node *type) {
    if (type == NULL)
        return ucg_new(VOID);
    if (type->token->type == VOID)
        return ucg_new(VOID);
    if (type->token->type == STRUCT) {
        Node *decl = type->declared;
        if (decl == NULL)
            return ucg_new(VOID);
        if (decl->token->ucg == NULL)
            codegen_struct(decl);
        return decl->token->ucg;
    }
    if (type->token->type == SPEC) {
        Node *decl = type->declared;
        if (decl == NULL)
            return ucg_new(VOID);
        if (decl->token->ucg == NULL)
            codegen_spec(decl);
        return decl->token->ucg;
    }
    if (type->token->type == ARRAY) {
        Ucg *array = ucg_new(ARRAY);
        array->item_type = codegen_type_of(type->data_type);
        return array;
    }
    if (type->token->type == REF) {
        Ucg *ref = ucg_new(REF);
        ref->to_ref = codegen_type_of(type->data_type);
        return ref;
    }
    if (type->token->type == FN_TYPE) {
        Ucg *fn = ucg_new(FN_TYPE);
        fn->ret = codegen_type_of(type->data_type);
        for (int i = 0; i < type->children_count; i++) {
            Ucg *param = ucg_new(PARAM);
            param->data_type = codegen_type_of(type->children[i]);
            append(fn->params, param);
        }
        return fn;
    }
    Type kind = INT;
    if (type->token->type == FLOAT)
        kind = FLOAT;
    Ucg *new = ucg_new(kind);
    new->bits = type->token->bits;
    FLAG_PUT(new->flags, UCG_UINT, (type->token->flags & TOKEN_UINT));
    return new;
}

Ucg *codegen_value(Node *type, char *text) {
    Ucg *new = ucg_new(VAL_CREATE);
    new->value = text;
    new->data_type = codegen_type_of(type);
    return new;
}

Ucg *codegen_struct(Node *node) {
    Ucg *new = ucg_new(STRUCT);
    new->name = node->token->name;
    node->token->ucg = new;
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        if (child->token->type == DECLARE && (child->token->flags & TOKEN_PUB)) {
            child->token->name = fmt("%s.%s", new->name, child->token->name);
            Ucg *type = codegen_type_of(child->data_type);
            child->token->ucg = ucg_inst(GLOBAL, child->token->name, type, NULL);
        }
        if (child->token->type == DECLARE && !(child->token->flags & TOKEN_PUB)) {
            Ucg *attr = ucg_new(VAR);
            attr->name = child->token->name;
            attr->data_type = codegen_type_of(child->data_type);
            append(new->attrs, attr);
        }
        if (child->token->type == FN_DEC) {
            child->token->ucg = codegen_decl(child);
            child->token->ucg->name = fmt("%s.%s", new->name, child->token->name);
        }
    }
    append(ucg.insts, new);
    return new;
}

//     spec Shape:                    struct Shape.circle(radius f32)
//         circle(radius f32)   ->    struct Shape.rect(w f32, h f32)
//         rect(w f32, h f32)         struct Shape.empty()
//         empty                      spec Shape(Shape.circle, Shape.rect, Shape.empty)
//
//     LLVM     Shape { tag, room }     room = biggest case
Ucg *codegen_spec(Node *node) {
    Ucg *new = ucg_new(SPEC);
    new->name = node->token->name;
    node->token->ucg = new;
    for (int i = 0; i < node->children_count; i++) {
        Node *one = node->children[i];
        Ucg *data = ucg_new(STRUCT);
        data->name = fmt("%s.%s", new->name, one->token->name);
        for (int j = 0; j < one->params_count; j++) {
            Ucg *attr = ucg_new(VAR);
            attr->name = one->params[j]->token->name;
            attr->data_type = codegen_type_of(one->params[j]->data_type);
            append(data->attrs, attr);
        }
        one->token->ucg = data;
        append(ucg.insts, data);
        append(new->attrs, data);
    }
    append(ucg.insts, new);
    return new;
}

Ucg *ucg_fn(char *name, Ucg *ret) {
    Ucg *new = ucg_new(FN_DEC);
    new->name = name;
    new->ret = ret;
    return new;
}

Ucg *ucg_param(Ucg *fn, char *name, Ucg *type) {
    Ucg *new = ucg_new(PARAM);
    new->name = name;
    new->data_type = type;
    append(fn->params, new);
    return new;
}

Ucg *codegen_decl(Node *node) {
    Ucg *fn = ucg_fn(node->token->name, codegen_type_of(node->ret_type));
    for (int i = 0; i < node->params_count; i++) {
        Node *param = node->params[i];
        Ucg *type = codegen_type_of(param->data_type);
        param->token->ucg = ucg_param(fn, param->token->name, type);
    }
    //     fn sum(args i32[])     pack length follows the array
    if (is_pack_fn(node)) {
        Node *pack = node->params[node->params_count - 1];
        Ucg *i32 = codegen_type_of(new_type(INT, 32, false));
        ucg_param(fn, fmt("%s.n", pack->token->name), i32);
    }
    fn->type = node->token->type;
    if (fn->type == PROTO) {
        set_c_widths(fn);
        fn->name = c_symbol(fn->name);
    }
    FLAG_PUT(fn->flags, UCG_VARG, (node->token->flags & TOKEN_VARG));
    return fn;
}

void ucg_end(Ucg *fn) {
    Ucg *last = ucg.insts[ucg.insts_count - 1];
    if (last->type != RETURN) {
        Ucg *zero = NULL;
        if (fn->ret->type != VOID) {
            zero = ucg_new(VAL_CREATE);
            zero->value = "0";
            zero->data_type = fn->ret;
        }
        ucg_inst(RETURN, NULL, zero, NULL);
    }
    append(ucg.insts, ucg_new(END));
}

bool has_ref_type(Node *id) {
    bool ok = id && id->declared && id->declared->value_type;
    return ok && id->declared->value_type->token->type == REF;
}

//     same(&a)      declared is the fn, look at ret_type
//     r             declared is a DECLARE
bool returns_ref(Node *call) {
    Node *fn = call->declared;
    bool cond0 = call->token->type == FN_CALL && fn && fn->ret_type;
    return cond0 && fn->ret_type->token->type == REF;
}

Ucg *codegen_dest(Node *left) {
    // clang-format off
    switch (left->token->type) {
    case ID: {
        Ucg *declared = left->declared->token->ucg;
        if (has_ref_type(left))
            return ucg_inst(DREF, NULL, declared, NULL);
        return declared;
    }
    case DOT: {
        //     a.next.value     next is &Node, load before the next gep
        Ucg *base = codegen_dest(left->left);
        Node *base_type = left->left->value_type;
        bool is_ref = base_type && base_type->token->type == REF;
        //     list[i]     T=&Node     [] already yields the pointer
        bool kept = left->left->token->type == ACCESS && is_ref;
        if (is_ref && !kept)
            base = ucg_inst(DREF, NULL, base, NULL);
        Node *i32 = new_type(INT, 32, false);
        Ucg *index = codegen_value(i32, fmt("%d", left->token->index));
        return ucg_inst(DOT, "attr", base, index);
    }
    case ACCESS: {
        //     list[i]     left is the call to operator []
        if (left->right == NULL)
            return codegen_dest(left->left);
        ura_codegen(left->left);
        ura_codegen(left->right);
        Ucg *array = left->left->token->ucg;
        return ucg_inst(ACCESS, "access", array, left->right->token->ucg);
    }
    case FN_CALL: {
        //     a.last() = 9     take the address, not the loaded value
        ura_codegen(left);
        if (left->token->ucg->type == DREF)
            return left->token->ucg->left;
        return left->token->ucg;
    }
    default: {
        ura_codegen(left);
        return left->token->ucg;
    }
    }
    // clang-format on
}

Node *find_clean(Node *owner) {
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *fn = ura.tree->children[i];
        bool is_fn = fn->token->type == FN_DEC && fn->token->name;
        bool is_clean = is_fn && strcmp2(fn->token->name, "operator.clean");
        bool cond0 = !is_clean || fn->params_count != 1;
        if (cond0)
            continue;
        if (fn->params[0]->data_type->data_type->declared == owner)
            return fn;
    }
    return NULL;
}

//     struct Text: data String     Text needs clean     String has one
//     parent has clean             child needs clean
bool needs_clean(Node *type) {
    if (is_any(type))
        return true;
    //     spec Maybe: some(String)     Maybe needs clean
    bool is_spec = type->token->type == SPEC && type->declared;
    for (int i = 0; is_spec && i < type->declared->children_count; i++) {
        Node *one = type->declared->children[i];
        for (int j = 0; j < one->params_count; j++) {
            if (needs_clean(one->params[j]->data_type))
                return true;
        }
    }
    if (type->token->type != STRUCT)
        return false;
    //     x Foo     unknown type     error already listed
    if (type->declared == NULL)
        return false;
    for (Node *up = type->declared; up; up = find_parent(up)) {
        if (find_clean(up))
            return true;
    }
    for (int i = 0; i < type->declared->children_count; i++) {
        Node *attr = type->declared->children[i];
        bool cond0 = attr->token->type == DECLARE && !(attr->token->flags & TOKEN_PUB);
        cond0 = cond0 && needs_clean(attr->data_type);
        if (cond0)
            return true;
    }
    return false;
}

//     dog: Dog from Animal, attrs a b
//
//     clean(&dog)                    Dog
//     clean(&dog as &Animal)         parents, child first
//     clean(dog.b)  clean(dog.a)     attrs, last first
//     i8[]                           free
void codegen_clean(Ucg *target, Node *type) {
    if (type->token->type == ARRAY) {
        ucg_inst(FREE, NULL, target, NULL);
        return;
    }
    if (is_any(type)) {
        Node *decl = type->declared;
        Node *text = find_child(decl, DECLARE, "type");
        Node *data = find_child(decl, DECLARE, "data");
        Node *i32 = new_type(INT, 32, false);
        Ucg *name = ucg_inst(DOT, "attr", target, codegen_value(i32, fmt("%d", text->token->index)));
        codegen_clean(name, text->data_type);
        Ucg *buff = ucg_inst(DOT, "attr", target, codegen_value(i32, fmt("%d", data->token->index)));
        Ucg *ptr = ucg_inst(DREF, NULL, buff, NULL);
        ucg_inst(FREE, NULL, ptr, NULL);
        return;
    }
    if (type->token->type == SPEC) {
        codegen_clean_spec(target, type->declared);
        return;
    }
    for (Node *up = type->declared; up; up = find_parent(up)) {
        Node *clean = find_clean(up);
        if (clean == NULL)
            continue;
        Ucg *self = ucg_inst(ADDR, NULL, target, NULL);
        if (up != type->declared) {
            Ucg *to = codegen_type_of(clean->params[0]->data_type);
            self = ucg_inst(CAST, NULL, self, to);
        }
        Ucg *call = ucg_inst(FN_CALL, NULL, clean->token->ucg, NULL);
        append(call->args, self);
        //     Status from operator clean is dropped, then cleaned
        if (clean->ret_type && needs_clean(clean->ret_type)) {
            Ucg *held = ucg_inst(VAR, "clean.ret", codegen_type_of(clean->ret_type), NULL);
            ucg_inst(ASSIGN, NULL, held, call);
            codegen_clean(held, clean->ret_type);
        }
    }
    Node *owner = type->declared;
    for (int i = owner->children_count - 1; i >= 0; i--) {
        Node *attr = owner->children[i];
        bool cond0 = attr->token->type != DECLARE || (attr->token->flags & TOKEN_PUB);
        cond0 = cond0 || !needs_clean(attr->data_type);
        if (cond0)
            continue;
        Node *i32 = new_type(INT, 32, false);
        Ucg *index = codegen_value(i32, fmt("%d", attr->token->index));
        codegen_clean(ucg_inst(DOT, "attr", target, index), attr->data_type);
    }
}

//     t1 = load (attr e, 0)               tag
//     if:
//     then t1 == 1:
//         t3 = cast (attr e, 1) to &Age.error
//         clean attrs of t3, last first
//     end
void codegen_clean_spec(Ucg *target, Node *spec) {
    Node *i32 = new_type(INT, 32, false);
    Ucg *tag = ucg_inst(DOT, "attr", target, codegen_value(i32, "0"));
    Ucg *stored = ucg_inst(DREF, NULL, tag, NULL);
    Ucg *head = NULL;
    Ucg *then = NULL;
    for (int i = 0; i < spec->children_count; i++) {
        Node *one = spec->children[i];
        bool has_clean = false;
        for (int j = 0; j < one->params_count; j++)
            has_clean = has_clean || needs_clean(one->params[j]->data_type);
        if (!has_clean)
            continue;
        if (head == NULL)
            head = ucg_bloc(IF, NULL);
        else
            then->next = ucg_bloc(ELIF, head);
        //     if:     test first, then then
        char *number = fmt("%d", one->token->index);
        Ucg *same = ucg_inst(EQ, NULL, stored, codegen_value(i32, number));
        then = ucg_bloc(THEN, head);
        then->cond = same;
        Ucg *room = ucg_inst(DOT, "attr", target, codegen_value(i32, "1"));
        Ucg *ref = ucg_new(REF);
        ref->to_ref = one->token->ucg;
        Ucg *data = ucg_inst(CAST, NULL, room, ref);
        for (int j = one->params_count - 1; j >= 0; j--) {
            Node *type = one->params[j]->data_type;
            if (!needs_clean(type))
                continue;
            Ucg *at = ucg_inst(DOT, "attr", data, codegen_value(i32, fmt("%d", j)));
            codegen_clean(at, type);
        }
    }
    if (head)
        ucg_bloc(ENDIF, head);
}

//     @heap a:     save alloc.current     push     pop restores
void codegen_current_push(Ucg *gb, Node *node, Ucg *addr, char *save_name) {
    Ucg *save = ucg_inst(VAR, save_name, gb->data_type, NULL);
    save->flags |= UCG_SET;
    Ucg *old = ucg_inst(DREF, NULL, gb, NULL);
    ucg_inst(ASSIGN, NULL, save, old);
    ucg_inst(ASSIGN, NULL, gb, addr);
    node->token->ucg = save;
}

void codegen_current_pop(Ucg *gb, Node *node) {
    if (node == NULL || node->token->ucg == NULL || gb == NULL)
        return;
    Ucg *prev = ucg_inst(DREF, NULL, node->token->ucg, NULL);
    ucg_inst(ASSIGN, NULL, gb, prev);
}

void codegen_current_unwind(Node *exit_node) {
    Type leave = exit_node->token->type;
    for (int s = ura.scopes_count - 1; s >= 0; s--) {
        Node *scope = ura.scopes[s];
        int end = scope->children_count;
        for (int j = 0; j < scope->children_count; j++) {
            if (scope->children[j] == exit_node) {
                end = j;
                break;
            }
        }
        for (int j = end - 1; j >= 0; j--) {
            Type t = scope->children[j]->token->type;
            if (t == ALLOCATOR)
                codegen_current_pop(ucg.alloc_gb, scope->children[j]);
            if (t == RUN)
                codegen_current_pop(ucg.thread_gb, scope->children[j]);
        }
        bool stop_ret = leave == RETURN && scope->token->type == FN_DEC;
        bool stop_brk = leave != RETURN && scope == exit_node->declared;
        if (stop_ret || stop_brk)
            break;
    }
}

void codegen_body(Node *node, int start) {
    enter_scope(node);
    bool is_done = false;
    for (int i = start; ; i++) {
        bool cond0 = i < node->children_count && !is_done;
        if (!cond0) break;
        Node *child = node->children[i];
        ura_codegen(child);
        is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
        is_done = is_done || leaves(child);
    }
    for (int i = node->children_count - 1; !is_done && i >= start; i--) {
        Type t = node->children[i]->token->type;
        if (t == ALLOCATOR)
            codegen_current_pop(ucg.alloc_gb, node->children[i]);
        if (t == RUN)
            codegen_current_pop(ucg.thread_gb, node->children[i]);
    }
    exit_scope();
}

Ucg *ucg_bloc(Type type, Ucg *base) {
    Ucg *new = ucg_new(type);
    new->base = base ? base : new;
    append(ucg.insts, new);
    return new;
}

//     code < 128      'a'   [97]
//     code < 2048     'é'   [195, 169]
//     code < 65536    '浦'  3 bytes
//     code < 1114112  '🌊'  4 bytes
//     buff[5] = {0}         byte after the letter is 0
Ucg *codegen_unic(Ucg *code) {
    Node *i32 = new_type(INT, 32, false);
    Node *i8 = new_type(INT, 8, false);
    Ucg *wide = codegen_type_of(i32);
    Ucg *n = ucg_inst(CAST, NULL, code, wide);
    Ucg *item = codegen_type_of(i8);
    Ucg *text = ucg_inst(ARRAY_VALUE, NULL, item, NULL);
    Ucg *zero = codegen_value(i8, "0");
    for (int i = 0; i < 5; i++)
        append(text->items, zero);
    int below[] = { 128, 2048, 65536, 1114112 };
    int marker[] = { 0, 192, 224, 240 };
    Ucg *head = ucg_bloc(IF, NULL);
    Ucg *then = NULL;
    for (int count = 1; count <= 4; count++) {
        if (count > 1)
            then->next = ucg_bloc(ELIF, head);
        Ucg *limit = codegen_value(i32, fmt("%d", below[count - 1]));
        Ucg *cond = ucg_op(LT, n, limit, false);
        then = ucg_bloc(THEN, head);
        then->cond = cond;
        int place = 1;
        for (int i = count - 1; i >= 0; i--) {
            Ucg *digit = ucg_op(DIV, n, codegen_value(i32, fmt("%d", place)), false);
            Ucg *byte = digit;
            if (i == 0)
                byte = ucg_op(ADD, digit, codegen_value(i32, fmt("%d", marker[count - 1])), false);
            if (i != 0) {
                byte = ucg_op(MOD, digit, codegen_value(i32, "64"), false);
                byte = ucg_op(ADD, byte, codegen_value(i32, "128"), false);
            }
            Ucg *at = ucg_inst(ACCESS, "letter", text, codegen_value(i32, fmt("%d", i)));
            Ucg *narrow = ucg_inst(CAST, NULL, byte, item);
            ucg_inst(ASSIGN, NULL, at, narrow);
            place *= 64;
        }
    }
    ucg_bloc(ENDIF, head);
    return text;
}

//     data T[] + size     borrow alloc.current
//     Maybe zero          none()     Heap.chunks stays on Raw
bool type_is_array(Node *type) {
    bool cond0 = type == NULL || type->token->type != STRUCT;
    if (cond0)
        return false;
    for (Node *up = type->declared; up; up = find_parent(up)) {
        Node *data = find_child(up, DECLARE, "data");
        Node *size = find_child(up, DECLARE, "size");
        bool cond1 = data && data->data_type && data->data_type->token->type == ARRAY;
        bool cond2 = size && size->data_type && size->data_type->token->type == INT;
        bool cond3 = cond1 && cond2;
        if (cond3)
            return true;
    }
    return false;
}

Node *type_owner(Node *type) {
    if (type == NULL)
        return NULL;
    if (type->declared)
        return type->declared;
    return type;
}

bool type_has_heap(Node *type) {
    Node *owner = type_owner(type);
    if (owner == NULL)
        return false;
    Node *heap = find_child(owner, DECLARE, "heap");
    return heap && heap->data_type && heap->data_type->token->type == SPEC;
}

void stamp_heap_slot(Ucg *base, Node *type) {
    Node *owner = type_owner(type);
    if (base == NULL || owner == NULL)
        return;
    Node *heap = find_child(owner, DECLARE, "heap");
    bool is_spec = heap && heap->data_type && heap->data_type->token->type == SPEC;
    if (!is_spec)
        return;
    codegen_type_of(heap->data_type);
    Node *some = find_child(heap->data_type->declared, CASE, "some");
    if (some == NULL || some->token->ucg == NULL)
        return;
    Node *i32 = new_type(INT, 32, false);
    Ucg *cur = ucg_inst(DREF, NULL, ucg.alloc_gb, NULL);
    Ucg *nullp = ucg_inst(ARRAY_VALUE, NULL, codegen_type_of(ura.alloc_type), NULL);
    Ucg *live = ucg_inst(NQ, NULL, cur, nullp);
    Ucg *head = ucg_bloc(IF, NULL);
    Ucg *then = ucg_bloc(THEN, head);
    then->cond = live;
    Ucg *at = codegen_value(i32, fmt("%d", heap->token->index));
    Ucg *slot = ucg_inst(DOT, "heap", base, at);
    Ucg *tag = ucg_inst(DOT, "attr", slot, codegen_value(i32, "0"));
    char *number = fmt("%d", some->token->index);
    ucg_inst(ASSIGN, NULL, tag, codegen_value(i32, number));
    Ucg *room = ucg_inst(DOT, "attr", slot, codegen_value(i32, "1"));
    Ucg *ref = ucg_new(REF);
    ref->to_ref = some->token->ucg;
    Ucg *data = ucg_inst(CAST, NULL, room, ref);
    Ucg *value = ucg_inst(DOT, "attr", data, codegen_value(i32, "0"));
    ucg_inst(ASSIGN, NULL, value, cur);
    ucg_bloc(ENDIF, head);
}

void stamp_value(Ucg *base, Node *type, int depth) {
    if (!ura.alloc_type || ucg.alloc_gb == NULL || base == NULL || type == NULL)
        return;
    if (depth > 6)
        return;
    if (type_is_array(type) || type_has_heap(type))
        stamp_heap_slot(base, type);
    if (type_is_array(type))
        return;
    Node *owner = type_owner(type);
    if (owner == NULL || owner->token->type != STRUCT)
        return;
    Node *i32 = new_type(INT, 32, false);
    for (int i = 0; i < owner->children_count; i++) {
        Node *field = owner->children[i];
        if (field->token->type != DECLARE || (field->token->flags & TOKEN_PUB))
            continue;
        if (field->data_type == NULL)
            continue;
        Ucg *at = codegen_value(i32, fmt("%d", field->token->index));
        Ucg *slot = ucg_inst(DOT, field->token->name, base, at);
        stamp_value(slot, field->data_type, depth + 1);
    }
}

void stamp_array(Node *decl) {
    stamp_value(decl->token->ucg, decl->data_type, 0);
}

//     [10, 20]     pack list     fill through operator[]=
Node *list_set(Node *type) {
    bool has_tree = ura.tree != NULL;
    if (!has_tree)
        return NULL;
    for (int j = 0; j < ura.tree->children_count; j++) {
        Node *fn = ura.tree->children[j];
        bool named = fn->token->type == FN_DEC && fn->token->name;
        named = named && strcmp2(fn->token->name, "operator[]=");
        bool owns = named && slot_owner(fn, type);
        if (!owns)
            continue;
        Node *want = fn->params[1]->data_type;
        bool is_ref = want && want->token->type == REF;
        if (is_ref)
            want = want->data_type;
        bool is_i32 = want && want->token->type == INT && want->token->bits == 32;
        is_i32 = is_i32 && !(want->token->flags & TOKEN_UINT);
        if (is_i32)
            return fn;
    }
    return NULL;
}

void fill_pack_list(Ucg *list, Node *node) {
    Node *set = list_set(node->value_type);
    bool has_set = set && set->token->ucg;
    if (!has_set)
        return;
    Node *i32 = new_type(INT, 32, false);
    for (int i = 0; i < node->children_count; i++) {
        ura_codegen(node->children[i]);
        Ucg *self = ucg_inst(ADDR, NULL, list, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, set->token->ucg, NULL);
        append(call->args, self);
        append(call->args, codegen_value(i32, fmt("%d", i)));
        append(call->args, node->children[i]->token->ucg);
    }
}

Ucg *pack_len_value(void) {
    return ucg_inst(DREF, NULL, ucg.pack_len, NULL);
}

Ucg *codegen_any_copy(Ucg *got) {
    Ucg *pack = ucg_inst(ANY, "copy", got, NULL);
    FLAG_PUT(pack->flags, UCG_PACK, true);
    return pack;
}

//     take(args)     list; list[i] = args[i]
Ucg *fill_list_from_pack(Ucg *arr, Node *list_type) {
    Node *set = list_set(list_type);
    Ucg *list = ucg_inst(VAR, "list", codegen_type_of(list_type), NULL);
    Node *i32 = new_type(INT, 32, false);
    Ucg *counter = ucg_inst(VAR, "pack.index", codegen_type_of(i32), NULL);
    ucg_inst(ASSIGN, NULL, counter, codegen_value(i32, "0"));
    Ucg *head = ucg_bloc(LOOP, NULL);
    Ucg *n = ucg_inst(DREF, NULL, counter, NULL);
    Ucg *cond = ucg_inst(LT, NULL, n, pack_len_value());
    Ucg *then = ucg_bloc(THEN, head);
    then->cond = cond;
    Ucg *slot = ucg_inst(ACCESS, "access", arr, n);
    Ucg *got = ucg_inst(DREF, NULL, slot, NULL);
    if (is_any(list_item(list_type)))
        got = codegen_any_copy(got);
    bool has_set = set && set->token->ucg;
    if (has_set) {
        Ucg *self = ucg_inst(ADDR, NULL, list, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, set->token->ucg, NULL);
        append(call->args, self);
        append(call->args, n);
        append(call->args, got);
    }
    Ucg *next = ucg_inst(ADD, NULL, n, codegen_value(i32, "1"));
    ucg_inst(ASSIGN, NULL, counter, next);
    ucg_bloc(ENDLOOP, head);
    return ucg_inst(DREF, NULL, list, NULL);
}

//     x = a + 1          t0 = load a
//                        t1 = add t0, 1
//                        assign x, t1
//     result             node->token->ucg
void ura_codegen(Node *node) {
    if (node->token && node->token->file) {
        ucg.file = node->token->file;
        ucg.line = node->token->line;
    }
    // clang-format off
    switch (node->token->type) {
    case SCOPE: {
        //     1 structs     2 fn / global headers     3 bodies
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool cond0 = child->token->type == STRUCT && child->token->ucg == NULL;
            if (cond0) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                codegen_struct(child);
            }
            if (child->token->type == ENUM) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                for (int j = 0; j < child->children_count; j++) {
                    Node *method = child->children[j];
                    if (method->token->type != FN_DEC)
                        continue;
                    method->token->ucg = codegen_decl(method);
                    method->token->ucg->name = fmt("%s.%s", child->token->name, method->token->name);
                }
            }
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool is_fn = includes(child->token->type, FN_DEC, PROTO, NULL);
            if (is_fn) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                child->token->ucg = codegen_decl(child);
            }
            if (child->token->type == DECLARE) {
                ucg.file = child->token->file;
                ucg.line = child->token->line;
                Ucg *type = codegen_type_of(child->data_type);
                child->token->ucg = ucg_inst(GLOBAL, child->token->name, type, NULL);
            }
        }
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        break;
    }
    case STRUCT: {
        if (node->token->ucg == NULL)
            codegen_struct(node);
        for (int i = 0; i < node->children_count; i++) {
            if (node->children[i]->token->type == STRUCT)
                ura_codegen(node->children[i]);
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type != FN_DEC)
                continue;
            //     struct inside fn     methods wait until the fn ends
            if (ucg.fn_depth) {
                append(ucg.pending, child);
            } else {
                ura_codegen(child);
            }
        }
        break;
    }
    case ENUM: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type != FN_DEC)
                continue;
            if (ucg.fn_depth) {
                append(ucg.pending, child);
            } else {
                ura_codegen(child);
            }
        }
        break;
    }
    case PROTO: append(ucg.insts, node->token->ucg); break;
    case LINK: {
        if (node->token->string)
            ucg_link(node->token->string);
        break;
    }
    case FN_DEC: {
        append(ucg.insts, node->token->ucg);
        ucg.numbers = 0;
        ucg.fn_depth++;
        Ucg *saved_len = ucg.pack_len;
        ucg.pack_len = NULL;
        bool pack_fn = is_pack_fn(node) && node->token->ucg;
        pack_fn = pack_fn && node->token->ucg->params_count > 0;
        if (pack_fn)
            ucg.pack_len = node->token->ucg->params[node->token->ucg->params_count - 1];
        codegen_body(node, 0);
        ucg.pack_len = saved_len;
        ucg.fn_depth--;
        ucg_end(node->token->ucg);
        if (ucg.fn_depth == 0) {
            Node **todo = ucg.pending;
            long count = ucg.pending_count;
            zero_init(ucg.pending);
            for (long i = 0; i < count; i++)
                ura_codegen(todo[i]);
        }
        break;
    }
    case FN_CALL: {
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg *call = NULL;
        //     f(x)     f is a fn value     load, then indirect call
        Node *fn_var = node->left;
        bool is_val = fn_var && includes(fn_var->token->type, DECLARE, PARAM, NULL);
        is_val = is_val && fn_var->data_type && fn_var->data_type->token->type == FN_TYPE;
        if (is_val) {
            Ucg *sig = codegen_type_of(fn_var->data_type);
            Ucg *ptr = ucg_inst(DREF, NULL, fn_var->token->ucg, NULL);
            call = ucg_inst(FN_CALL, NULL, sig, NULL);
            call->fn_val = ptr;
        } else {
            call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        }
        for (int i = 0; i < node->children_count; i++)
            append(call->args, node->children[i]->token->ucg);
        if (has_pack(node->declared)) {
            int n = 0;
            for (int i = 0; i < node->children_count; i++) {
                Node *list = node->children[i];
                bool is_list = list->token->type == ARRAY_VALUE;
                if (is_list)
                    n = list->children_count;
            }
            Node *i32 = new_type(INT, 32, false);
            append(call->args, codegen_value(i32, fmt("%d", n)));
        }
        node->token->ucg = call;
        //     [] / last()     return &T, read as T
        //     T = &Node       stays the pointer
        bool load_ref = returns_ref(node);
        bool kept = node->value_type && node->value_type->token->type == REF;
        if (load_ref && !kept)
            node->token->ucg = ucg_inst(DREF, NULL, call, NULL);
        break;
    }
    case RETURN: {
        Ucg *value = NULL;
        if (node->left) {
            ura_codegen(node->left);
            value = node->left->token->ucg;
        }
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        codegen_current_unwind(node);
        ucg_inst(RETURN, NULL, value, NULL);
        break;
    }
    case DECLARE: {
        if (node->token->ucg)
            break;
        Ucg *type = codegen_type_of(node->data_type);
        node->token->ucg = ucg_inst(VAR, node->token->name, type, NULL);
        stamp_array(node);
        break;
    }
    case ID: {
        //     square     bare fn name is the function as a value
        if (includes(node->declared->token->type, FN_DEC, PROTO, NULL)) {
            node->token->ucg = node->declared->token->ucg;
            break;
        }
        //     x &i32        load address, load i32
        //     T=&Node       one load, the pointer
        Ucg *value = ucg_inst(DREF, NULL, node->declared->token->ucg, NULL);
        bool kept = has_ref_type(node) && node->value_type;
        kept = kept && same_type(node->value_type, node->declared->value_type);
        bool peel = has_ref_type(node) && !kept;
        if (peel)
            value = ucg_inst(DREF, NULL, value, NULL);
        node->token->ucg = value;
        break;
    }
    case ACCESS: case DOT: {
        //     args.size     pack length
        bool pack_size = node->token->type == DOT && (node->token->flags & TOKEN_PACK);
        if (pack_size) {
            node->token->ucg = pack_len_value();
            break;
        }
        //     list[i]     T=&Node     [] already yields the pointer
        bool kept = node->token->type == ACCESS && node->right == NULL;
        kept = kept && node->value_type && node->value_type->token->type == REF;
        Ucg *dest = codegen_dest(node);
        if (kept)
            node->token->ucg = dest;
        if (!kept)
            node->token->ucg = ucg_inst(DREF, NULL, dest, NULL);
        break;
    }
    case ADDR: {
        //     data[i]     slot is &Node     &data[i] loads the pointer
        Node *held = node->left->value_type;
        bool kept = held && held->token->type == REF;
        if (kept) {
            ura_codegen(node->left);
            node->token->ucg = node->left->token->ucg;
            break;
        }
        Ucg *dest = codegen_dest(node->left);
        node->token->ucg = ucg_inst(ADDR, NULL, dest, NULL);
        break;
    }
    case INT: case FLOAT: {
        node->token->ucg = codegen_value(node->value_type, node->token->num);
        break;
    }
    case STRING_VALUE: {
        //     "hi"     [104, 105, 0]
        Node *item = node->value_type->data_type;
        Ucg *array = ucg_inst(ARRAY_VALUE, NULL, codegen_type_of(item), NULL);
        char *text = node->token->string;
        for (int i = 0; i <= (int)strlen(text); i++)
            append(array->items, codegen_value(item, fmt("%d", text[i])));
        array->value = text;
        node->token->ucg = array;
        break;
    }
    case ARRAY_VALUE: {
        //     list Array<i32> = [10, 20, 30]
        //         ->  list; list[i] = item     pack push
        //         ->  list; list.push(10); ...     one-arg push
        bool is_list = node->declared && node->value_type;
        is_list = is_list && takes_operator(node->value_type);
        if (is_list) {
            bool is_slot = node->declared->token->name != NULL;
            is_slot = is_slot && strcmp2(node->declared->token->name, "operator[]=");
            Ucg *type = codegen_type_of(node->value_type);
            Ucg *var = ucg_inst(VAR, "list", type, NULL);
            bool is_pack = (node->declared->token->flags & TOKEN_PACK) && !is_slot;
            Node *want = NULL;
            if (is_pack)
                want = list_item(node->value_type);
            bool pack_list = is_pack && want;
            if (pack_list)
                fill_pack_list(var, node);
            if (!pack_list) {
                for (int i = 0; i < node->children_count; i++) {
                    Node *child = node->children[i];
                    if (is_slot) {
                        ura_codegen(child->left->children[0]);
                        ura_codegen(child->right);
                    } else {
                        ura_codegen(child);
                    }
                    Ucg *self = ucg_inst(ADDR, NULL, var, NULL);
                    Ucg *fn = node->declared->token->ucg;
                    Ucg *call = ucg_inst(FN_CALL, NULL, fn, NULL);
                    append(call->args, self);
                    if (is_slot) {
                        append(call->args, child->left->children[0]->token->ucg);
                        append(call->args, child->right->token->ucg);
                    } else {
                        append(call->args, child->token->ucg);
                    }
                }
            }
            node->token->ucg = ucg_inst(DREF, NULL, var, NULL);
            break;
        }
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg *item = codegen_type_of(node->value_type->data_type);
        Ucg *array = ucg_inst(ARRAY_VALUE, NULL, item, NULL);
        for (int i = 0; i < node->children_count; i++)
            append(array->items, node->children[i]->token->ucg);
        node->token->ucg = array;
        break;
    }
    case STRUCT_VALUE: case SPEC_VALUE: {
        //     declare attr Point       starts at 0
        //     attr.x = 10
        //     attr.y = 11
        //     load attr
        //
        //     Shape::rect(3.0, 4.0)
        //         attr.tag = 1
        //         t0 = cast attr.room to &Shape.rect
        Ucg *var = ucg_inst(VAR, "attr", codegen_type_of(node->value_type), NULL);
        Node *i32 = new_type(INT, 32, false);
        Ucg *base = var;
        if (node->token->type == SPEC_VALUE) {
            Ucg *tag = ucg_inst(DOT, "attr", var, codegen_value(i32, "0"));
            char *number = fmt("%d", node->declared->token->index);
            ucg_inst(ASSIGN, NULL, tag, codegen_value(i32, number));
            Ucg *room = ucg_inst(DOT, "attr", var, codegen_value(i32, "1"));
            Ucg *ref = ucg_new(REF);
            ref->to_ref = node->declared->token->ucg;
            base = ucg_inst(CAST, NULL, room, ref);
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *attr = node->children[i];
            if (attr->left == NULL)
                continue;
            ura_codegen(attr->left);
            Ucg *index = codegen_value(i32, fmt("%d", attr->token->index));
            Ucg *dest = ucg_inst(DOT, "attr", base, index);
            ucg_inst(ASSIGN, NULL, dest, attr->left->token->ucg);
        }
        node->token->ucg = ucg_inst(DREF, NULL, var, NULL);
        break;
    }
    case ADD: case SUB: case MUL: case DIV: case MOD:
    case BAND: case BOR: case BXOR: case LSHIFT: case RSHIFT:
    case EQ: case NQ: case GT: case LT: case GE: case LE:
    case AND: case OR: {
        ura_codegen(node->left);
        ura_codegen(node->right);
        Ucg *left = node->left->token->ucg;
        Ucg *right = node->right->token->ucg;
        bool is_uint = (node->left->value_type->token->flags & TOKEN_UINT);
        node->token->ucg = ucg_op(node->token->type, left, right, is_uint);
        break;
    }
    case NOT: case NEG: case BNOT: {
        ura_codegen(node->left);
        Ucg *value = node->left->token->ucg;
        node->token->ucg = ucg_inst(node->token->type, NULL, value, NULL);
        break;
    }
    case SIZEOF: {
        Ucg *type = codegen_type_of(node->right);
        node->token->ucg = ucg_inst(SIZEOF, NULL, type, NULL);
        break;
    }
    case ASSERT: {
        ura_codegen(node->children[0]);
        Ucg *cond = node->children[0]->token->ucg;
        Ucg *check = ucg_inst(ASSERT, NULL, cond, NULL);
        bool has_msg = node->children_count > 1;
        if (has_msg)
            check->value = node->children[1]->token->string;
        node->token->ucg = check;
        break;
    }
    case ARGC: {
        node->token->ucg = ucg_inst(DREF, NULL, ucg.argc_gb, NULL);
        break;
    }
    case ARGV: {
        node->token->ucg = ucg_inst(DREF, NULL, ucg.argv_gb, NULL);
        break;
    }
    case FORMAT: {
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        Ucg **args = arena_alloc(node->children_count, sizeof(Ucg *));
        for (int i = 0; i < node->children_count; i++) {
            Node *value = node->children[i];
            Ucg *arg = value->token->ucg;
            bool is_letter = value->value_type && value->value_type->token->bits == 21;
            if (is_letter)
                arg = codegen_unic(arg);
            args[i] = arg;
        }
        Ucg *text = ucg_inst(FORMAT, NULL, NULL, NULL);
        text->value = node->token->string;
        for (int i = 0; i < node->children_count; i++)
            append(text->args, args[i]);
        node->token->ucg = text;
        break;
    }
    case CAST: {
        //     take(args)     pack T[]     list; list[i] = args[i]
        if (node->token->flags & TOKEN_PACK) {
            ura_codegen(node->left);
            node->token->ucg = fill_list_from_pack(node->left->token->ucg, node->value_type);
            break;
        }
        ura_codegen(node->left);
        Ucg *to = codegen_type_of(node->value_type);
        Ucg *cast = ucg_inst(CAST, NULL, node->left->token->ucg, to);
        bool from_uint = node->left->value_type && (node->left->value_type->token->flags & TOKEN_UINT);
        FLAG_PUT(cast->flags, UCG_UINT, from_uint);
        if (is_any(node->left->value_type)) {
            FLAG_PUT(cast->flags, UCG_PACK, true);
            cast->name = fmt("%T", node->value_type);
        }
        node->token->ucg = cast;
        break;
    }
    case ANY: {
        ura_codegen(node->left);
        Ucg *pack = ucg_inst(ANY, NULL, node->left->token->ucg, codegen_type_of(node->left->value_type));
        pack->value = fmt("%T", node->left->value_type);
        node->token->ucg = pack;
        break;
    }
    case ALLOCATOR: {
        //     @heap a:     push     body     pop
        //     return / break also pops
        Node *expr = node->left;
        bool is_ref = expr->value_type->token->type == REF;
        Ucg *addr = NULL;
        if (is_ref) {
            ura_codegen(expr);
            addr = expr->token->ucg;
        } else {
            bool place = includes(expr->token->type, ID, DOT, ACCESS, NULL);
            if (place) {
                addr = ucg_inst(ADDR, NULL, codegen_dest(expr), NULL);
            } else {
                ura_codegen(expr);
                Ucg *type = codegen_type_of(expr->value_type);
                Ucg *slot = ucg_inst(VAR, "alloc", type, NULL);
                ucg_inst(ASSIGN, NULL, slot, expr->token->ucg);
                addr = ucg_inst(ADDR, NULL, slot, NULL);
            }
        }
        codegen_current_push(ucg.alloc_gb, node, addr, "alloc_save");
        enter_scope(node);
        bool left = false;
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            ura_codegen(child);
            left = includes(child->token->type, RETURN, BRK, CNT, NULL);
            if (left)
                break;
        }
        exit_scope();
        if (!left)
            codegen_current_pop(ucg.alloc_gb, node);
        node->token->ucg = NULL;
        break;
    }
    case RUN: {
        //     @run p:     push     submit job
        //     captures     call the job here
        Node *expr = node->left;
        bool is_ref = expr->value_type->token->type == REF;
        Ucg *addr = NULL;
        if (is_ref) {
            ura_codegen(expr);
            addr = expr->token->ucg;
        } else {
            bool place = includes(expr->token->type, ID, DOT, ACCESS, HOLD, NULL);
            if (place) {
                addr = ucg_inst(ADDR, NULL, codegen_dest(expr), NULL);
            } else {
                ura_codegen(expr);
                Ucg *type = codegen_type_of(expr->value_type);
                Ucg *slot = ucg_inst(VAR, "thread", type, NULL);
                ucg_inst(ASSIGN, NULL, slot, expr->token->ucg);
                addr = ucg_inst(ADDR, NULL, slot, NULL);
            }
        }
        codegen_current_push(ucg.thread_gb, node, addr, "thread_save");
        enter_scope(node);
        Node *call = NULL;
        Node *job = NULL;
        if (node->children_count == 1)
            call = node->children[0];
        if (call && call->token->type == FN_CALL)
            job = call->declared;
        //     pool.submit(job fn() void)     job takes no captures
        Node *pool_ty = expr->value_type;
        if (pool_ty && pool_ty->token->type == REF)
            pool_ty = pool_ty->data_type;
        Node *sub = NULL;
        if (pool_ty && pool_ty->declared)
            sub = find_child(pool_ty->declared, FN_DEC, "submit");
        bool can_submit = job && sub && job->params_count == 0;
        can_submit = can_submit && job->token->ucg && sub->token->ucg;
        if (can_submit) {
            Ucg *run = ucg_inst(FN_CALL, NULL, sub->token->ucg, NULL);
            append(run->args, addr);
            append(run->args, job->token->ucg);
        } else {
            for (int i = 0; i < node->children_count; i++)
                ura_codegen(node->children[i]);
        }
        exit_scope();
        codegen_current_pop(ucg.thread_gb, node);
        node->token->ucg = NULL;
        break;
    }
    case ASSIGN: {
        bool unpack = (node->token->flags & TOKEN_UNPACK);
        if (unpack) {
            ura_codegen(node->left);
            ura_codegen(node->right);
            Ucg *dest = node->left->token->ucg;
            dest->flags |= UCG_SET;
            ucg_inst(ASSIGN, NULL, dest, node->right->token->ucg);
            for (int i = 0; i < node->children_count; i++)
                ura_codegen(node->children[i]);
            break;
        }
        Ucg *dest = NULL;
        if ((node->token->flags & TOKEN_REBIND))
            dest = node->left->declared->token->ucg;
        else
            dest = codegen_dest(node->left);
        if (node->left->token->type == DECLARE)
            dest->flags |= UCG_SET;
        ura_codegen(node->right);
        //     a = "bye"     CLEAN(a) after the new value
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        ucg_inst(ASSIGN, NULL, dest, node->right->token->ucg);
        break;
    }
    case ADD_ASSIGN: case SUB_ASSIGN:
    case MUL_ASSIGN: case DIV_ASSIGN: case MOD_ASSIGN:
    case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN: {
        Ucg *dest = codegen_dest(node->left);
        ura_codegen(node->right);
        bool is_uint = (node->left->value_type->token->flags & TOKEN_UINT);
        ucg_op(node->token->type, dest, node->right->token->ucg, is_uint);
        break;
    }
    case IF: {
        //     if a: x           IF
        //     elif b: y           THEN a     x
        //     else: z             ELIF
        //                         THEN b     y
        //                         ELSE       z
        //                       ENDIF
        //
        //     if as a value     write "if.N"     read if.N
        Ucg *result = NULL;
        if ((node->token->flags & TOKEN_VALUE)) {
            char *name = fmt("if.%zu", ucg.insts_count);
            result = ucg_inst(VAR, name, codegen_type_of(node->value_type), NULL);
        }
        Ucg *head = ucg_bloc(IF, NULL);
        Ucg *then = NULL;
        for (Node *branch = node; branch; branch = branch->next) {
            Type type = branch->token->type;
            if (type != IF)
                then->next = ucg_bloc(type, head);
            if (type != ELSE) {
                ura_codegen(branch->cond);
                then = ucg_bloc(THEN, head);
                then->cond = branch->cond->token->ucg;
            }
            if (!result)
                codegen_body(branch, 0);
            else {
                enter_scope(branch);
                int last = branch->children_count - 1;
                while (true) {
                    bool cond1 = last >= 0 && branch->children[last]->token->type == CLEAN;
                    bool cond2 = cond1 && branch->children[last]->declared;
                    if (!cond2) break;
                    last--;
                }
                bool is_done = false;
                for (int j = 0; ; j++) {
                    bool cond3 = j <= last && !is_done;
                    if (!cond3) break;
                    Node *child = branch->children[j];
                    ura_codegen(child);
                    is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
                    is_done = is_done || leaves(child);
                }
                Node *got = NULL;
                if (last >= 0)
                    got = branch->children[last];
                bool give = got && got->token->ucg && !is_done;
                if (give) {
                    Ucg *src = got->token->ucg;
                    if (got->token->type == HOLD)
                        src = ucg_inst(DREF, NULL, src, NULL);
                    ucg_inst(ASSIGN, NULL, result, src);
                }
                Node *moved = NULL;
                if (got && got->token->type == HOLD)
                    moved = got;
                for (int j = last + 1; !is_done && j < branch->children_count; j++) {
                    Node *child = branch->children[j];
                    bool skip = child->token->type == CLEAN && child->declared == moved;
                    if (!skip)
                        ura_codegen(child);
                }
                for (int j = branch->children_count - 1; !is_done && j >= 0; j--) {
                    Type t = branch->children[j]->token->type;
                    if (t == ALLOCATOR)
                        codegen_current_pop(ucg.alloc_gb, branch->children[j]);
                    if (t == RUN)
                        codegen_current_pop(ucg.thread_gb, branch->children[j]);
                }
                exit_scope();
            }
        }
        ucg_bloc(ENDIF, head);
        if (result)
            node->token->ucg = ucg_inst(DREF, NULL, result, NULL);
        break;
    }
    case CLEAN: {
        //     CLEAN from normalize     declared = the variable
        //     clean(x) from user       also zeros x
        //     token->ucg first         FORMAT held raw
        //     ID / DOT assign          no ucg yet     codegen_dest
        Node *var = node->declared;
        if (var) {
            Ucg *dest = var->token->ucg;
            if (dest == NULL)
                dest = codegen_dest(var);
            codegen_clean(dest, var->value_type);
            break;
        }
        Node *value = node->children[0];
        if (!needs_clean(value->value_type))
            break;
        Ucg *dest = codegen_dest(value);
        codegen_clean(dest, value->value_type);
        ucg_inst(ASSIGN, NULL, dest, codegen_value(value->value_type, "0"));
        break;
    }
    case HOLD: {
        //     hold t     read twice     clean at end of line
        if (node->token->ucg)
            break;
        Node *value = node->children[0];
        ura_codegen(value);
        char *name = "value";
        if (value->token->name)
            name = fmt("%s.value", value->token->name);
        Ucg *held = ucg_inst(VAR, name, codegen_type_of(value->value_type), NULL);
        ucg_inst(ASSIGN, NULL, held, value->token->ucg);
        node->token->ucg = held;
        break;
    }
    case MATCH: {
        //     case 1, 2:         if x == 1 or x == 2
        //     default:           else
        //     case rect(w, h):   if s.tag == 1:  w = &(s.room as Shape.rect).w
        //     match as a value   write "match.N"
        Ucg *result = NULL;
        bool as_value = (node->token->flags & TOKEN_VALUE) && node->value_type;
        if (as_value) {
            char *name = fmt("match.%zu", ucg.insts_count);
            result = ucg_inst(VAR, name, codegen_type_of(node->value_type), NULL);
        }
        Node *type = node->left->value_type;
        bool is_spec = type && type->token->type == SPEC;
        Node *i32 = new_type(INT, 32, false);
        Ucg *base = NULL;
        Ucg *subject = NULL;
        if (is_spec) {
            base = codegen_dest(node->left);
            Ucg *tag = ucg_inst(DOT, "attr", base, codegen_value(i32, "0"));
            subject = ucg_inst(DREF, NULL, tag, NULL);
        } else {
            ura_codegen(node->left);
            subject = node->left->token->ucg;
        }
        enter_scope(node);
        Ucg *head = ucg_bloc(IF, NULL);
        node->token->ucg = head;
        Ucg *then = NULL;
        for (int i = 0; i < node->children_count; i++) {
            Node *branch = node->children[i];
            bool is_case = branch->token->type == CASE;
            if (i > 0) {
                Type kind = ELIF;
                if (!is_case)
                    kind = ELSE;
                then->next = ucg_bloc(kind, head);
            }
            Ucg *cond = NULL;
            for (int j = 0; j < branch->params_count; j++) {
                Node *param = branch->params[j];
                Ucg *value = NULL;
                if (is_spec) {
                    char *number = fmt("%d", param->declared->token->index);
                    value = codegen_value(i32, number);
                } else {
                    ura_codegen(param);
                    value = param->token->ucg;
                }
                Ucg *same = value;
                bool raw_eq = type && includes(type->token->type, INT, ENUM, NULL);
                if (is_spec || raw_eq)
                    same = ucg_inst(EQ, NULL, subject, value);
                if (cond == NULL)
                    cond = same;
                else
                    cond = ucg_inst(OR, NULL, cond, same);
            }
            if (is_case) {
                then = ucg_bloc(THEN, head);
                then->cond = cond;
            }
            for (int j = 0; is_spec && j < branch->params_count; j++) {
                Node *param = branch->params[j];
                if (param->children_count == 0)
                    continue;
                Ucg *room = ucg_inst(DOT, "attr", base, codegen_value(i32, "1"));
                Ucg *ref = ucg_new(REF);
                ref->to_ref = param->declared->token->ucg;
                Ucg *data = ucg_inst(CAST, NULL, room, ref);
                for (int k = 0; k < param->children_count; k++) {
                    Node *decl = param->children[k];
                    ura_codegen(decl);
                    Ucg *index = codegen_value(i32, fmt("%d", k));
                    Ucg *at = ucg_inst(DOT, "attr", data, index);
                    ucg_inst(ASSIGN, NULL, decl->token->ucg, at);
                }
            }
            if (!result)
                codegen_body(branch, 0);
            else {
                enter_scope(branch);
                int last = branch->children_count - 1;
                while (true) {
                    bool cond4 = last >= 0 && branch->children[last]->token->type == CLEAN;
                    bool cond5 = cond4 && branch->children[last]->declared;
                    if (!cond5) break;
                    last--;
                }
                bool is_done = false;
                for (int j = 0; ; j++) {
                    bool cond6 = j <= last && !is_done;
                    if (!cond6) break;
                    Node *child = branch->children[j];
                    ura_codegen(child);
                    is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
                    is_done = is_done || leaves(child);
                }
                Node *got = NULL;
                if (last >= 0)
                    got = branch->children[last];
                bool gone = got && includes(got->token->type, RETURN, BRK, CNT, DECLARE, NULL);
                gone = gone || leaves(got);
                bool give = got && got->value_type && got->token->ucg && !gone && !is_done;
                if (give) {
                    Ucg *src = got->token->ucg;
                    if (got->token->type == HOLD)
                        src = ucg_inst(DREF, NULL, src, NULL);
                    ucg_inst(ASSIGN, NULL, result, src);
                }
                Node *moved = NULL;
                if (got && got->token->type == HOLD)
                    moved = got;
                for (int j = last + 1; !is_done && j < branch->children_count; j++) {
                    Node *child = branch->children[j];
                    bool skip = child->token->type == CLEAN && child->declared == moved;
                    if (!skip)
                        ura_codegen(child);
                }
                for (int j = branch->children_count - 1; !is_done && j >= 0; j--) {
                    Type t = branch->children[j]->token->type;
                    if (t == ALLOCATOR)
                        codegen_current_pop(ucg.alloc_gb, branch->children[j]);
                    if (t == RUN)
                        codegen_current_pop(ucg.thread_gb, branch->children[j]);
                }
                exit_scope();
            }
        }
        exit_scope();
        ucg_bloc(ENDIF, head);
        if (result)
            node->token->ucg = ucg_inst(DREF, NULL, result, NULL);
        break;
    }
    case LOOP: {
        Ucg *head = ucg_bloc(LOOP, NULL);
        node->token->ucg = head;
        ura_codegen(node->cond);
        Ucg *then = ucg_bloc(THEN, head);
        then->cond = node->cond->token->ucg;
        codegen_body(node, 0);
        ucg_bloc(ENDLOOP, head);
        break;
    }
    case COPY: {
        //     b = a     operator =     copy T; =(&copy, a); b takes copy
        ura_codegen(node->children[0]);
        if (is_any(node->value_type)) {
            Ucg *pack = ucg_inst(ANY, "copy", node->children[0]->token->ucg, NULL);
            FLAG_PUT(pack->flags, UCG_PACK, true);
            node->token->ucg = pack;
            break;
        }
        Ucg *copied = ucg_inst(VAR, "copy", codegen_type_of(node->value_type), NULL);
        Ucg *self = ucg_inst(ADDR, NULL, copied, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        append(call->args, self);
        append(call->args, node->children[0]->token->ucg);
        node->token->ucg = ucg_inst(DREF, NULL, copied, NULL);
        break;
    }
    case FOR: {
        //     for x in list:              x.index = 0
        //         body           ->       while in(&list, &x.index, &x):
        //                                     body
        //
        //     for n in args:              n.index = 0
        //         body           ->       while n.index < args.n:
        //                                     n = args[n.index]
        //                                     n.index = n.index + 1
        //                                     body
        ura_codegen(node->left);
        Node *i32 = new_type(INT, 32, false);
        Node *item = node->children[0];
        char *name = fmt("%s.index", item->token->name);
        Ucg *counter = ucg_inst(VAR, name, codegen_type_of(i32), NULL);
        ucg_inst(ASSIGN, NULL, counter, codegen_value(i32, "0"));
        ura_codegen(item);
        Ucg *head = ucg_bloc(LOOP, NULL);
        node->token->ucg = head;
        bool packed = (node->token->flags & TOKEN_PACK);
        if (packed) {
            Ucg *n = ucg_inst(DREF, NULL, counter, NULL);
            Ucg *cond = ucg_inst(LT, NULL, n, pack_len_value());
            Ucg *then = ucg_bloc(THEN, head);
            then->cond = cond;
            Ucg *arr = ucg_inst(DREF, NULL, node->left->token->ucg, NULL);
            Ucg *slot = ucg_inst(ACCESS, "access", arr, n);
            Ucg *got = ucg_inst(DREF, NULL, slot, NULL);
            Node *from = new_node(copy_token(item->token, ID));
            from->value_type = item->data_type;
            Node *args[] = { item, from };
            Node *assign = NULL;
            bool named = item->data_type && includes(item->data_type->token->type, STRUCT, SPEC, NULL);
            if (named)
                assign = find_fn(NULL, ASSIGN, NULL, args, 2);
            if (is_any(item->data_type)) {
                got = codegen_any_copy(got);
            } else if (assign && assign->token->ucg) {
                Ucg *copied_var = ucg_inst(VAR, "copy", codegen_type_of(item->data_type), NULL);
                Ucg *self = ucg_inst(ADDR, NULL, copied_var, NULL);
                Ucg *call = ucg_inst(FN_CALL, NULL, assign->token->ucg, NULL);
                append(call->args, self);
                bool want_ref = assign->params[1]->data_type->token->type == REF;
                if (want_ref)
                    append(call->args, slot);
                if (!want_ref)
                    append(call->args, got);
                got = ucg_inst(DREF, NULL, copied_var, NULL);
            }
            ucg_inst(ASSIGN, NULL, item->token->ucg, got);
            Ucg *one = codegen_value(i32, "1");
            Ucg *next = ucg_inst(ADD, NULL, n, one);
            ucg_inst(ASSIGN, NULL, counter, next);
            codegen_body(node, 1);
            ucg_bloc(ENDLOOP, head);
            break;
        }
        Ucg *index = ucg_inst(ADDR, NULL, counter, NULL);
        Ucg *value = ucg_inst(ADDR, NULL, item->token->ucg, NULL);
        Ucg *call = ucg_inst(FN_CALL, NULL, node->declared->token->ucg, NULL);
        append(call->args, node->left->token->ucg);
        append(call->args, index);
        append(call->args, value);
        Ucg *then = ucg_bloc(THEN, head);
        then->cond = call;
        codegen_body(node, 1);
        ucg_bloc(ENDLOOP, head);
        break;
    }
    case BRK: case CNT: {
        for (int i = 0; i < node->children_count; i++)
            ura_codegen(node->children[i]);
        codegen_current_unwind(node);
        ucg_bloc(node->token->type, node->declared->token->ucg);
        break;
    }
    default: break;
    }
    // clang-format on
}

// LLVM
//     f fn(i32) i32 = square
//     f(1)                 llvm_fn_type  ->  i32 (i32)
//     the pointer itself is i32 (i32)*
TypeRef llvm_fn_type(Ucg *ir) {
    int count = ir->params_count;
    TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
    for (int i = 0; i < count; i++)
        types[i] = llvm_type(ir->params[i]->data_type);
    return LLVMFunctionType(llvm_type(ir->ret), types, count, 0);
}

TypeRef llvm_type(Ucg *type) {
    Context ctx = ucg.ctx;
    // clang-format off
    switch (type->type) {
    case VOID:  return LLVMVoidTypeInContext(ctx);
    case ARRAY: return LLVMPointerType(llvm_type(type->item_type), 0);
    case REF:   return LLVMPointerType(llvm_type(type->to_ref), 0);
    case FN_TYPE: return LLVMPointerType(llvm_fn_type(type), 0);
    case STRUCT: case SPEC: {
        if (type->lltype == NULL)
            type->lltype = LLVMStructCreateNamed(ctx, type->name);
        return type->lltype;
    }
    case FLOAT: {
        if (type->bits == 16) return LLVMHalfTypeInContext(ctx);
        if (type->bits == 32) return LLVMFloatTypeInContext(ctx);
        if (type->bits == 64) return LLVMDoubleTypeInContext(ctx);
        if (X86_MACHINE && type->bits == 80) return LLVMX86FP80TypeInContext(ctx);
        return LLVMFP128TypeInContext(ctx);
    }
    default: return LLVMIntTypeInContext(ctx, type->bits);
    }
    // clang-format on
}

Value llvm_value(Ucg *value) {
    if (value->type != VAL_CREATE)
        return value->elem;
    TypeRef type = llvm_type(value->data_type);
    bool cond0 = value->data_type->type != INT && value->data_type->type != FLOAT;
    if (cond0)
        return LLVMConstNull(type);
    if (value->data_type->type == FLOAT)
        return LLVMConstReal(type, strtod(value->value, NULL));
    return LLVMConstIntOfString(type, value->value, 10);
}

bool llvm_is_float(Value value) {
    TypeKind kind = LLVMGetTypeKind(LLVMTypeOf(value));
    bool is_min = kind >= LLVMHalfTypeKind;
    bool is_max = kind <= LLVMFP128TypeKind;
    return is_min && is_max;
}

//     a i32 + b      add          a f32 + b      fadd
//     a i32 < b      icmp slt     a f32 < b      fcmp olt
//     a u32 / b      udiv         a u32 >> n     lshr
//     a = b          store b into a
void llvm_op(Ucg *inst) {
    // clang-format off
    OpCode opcodes[LAST + 1] = {
        [ADD] = LLVMAdd,     [SUB] = LLVMSub,    [MUL] = LLVMMul,
        [DIV] = LLVMSDiv,    [MOD] = LLVMSRem,
        [AND] = LLVMAnd, [OR] = LLVMOr,
        [BAND] = LLVMAnd,    [BOR] = LLVMOr,     [BXOR] = LLVMXor,
        [LSHIFT] = LLVMShl,  [RSHIFT] = LLVMAShr,
    };
    IntPredicate predicates[LAST + 1] = {
        [GT] = LLVMIntSGT, [LT] = LLVMIntSLT, [GE] = LLVMIntSGE,
        [LE] = LLVMIntSLE, [EQ] = LLVMIntEQ,  [NQ] = LLVMIntNE,
    };
    OpCode float_opcodes[LAST + 1] = {
        [ADD] = LLVMFAdd, [SUB] = LLVMFSub, [MUL] = LLVMFMul,
        [DIV] = LLVMFDiv, [MOD] = LLVMFRem,
    };
    RealPredicate float_predicates[LAST + 1] = {
        [GT] = LLVMRealOGT, [LT] = LLVMRealOLT, [GE] = LLVMRealOGE,
        [LE] = LLVMRealOLE, [EQ] = LLVMRealOEQ, [NQ] = LLVMRealUNE,
    };
    // clang-format on
    if ((inst->flags & UCG_UINT)) {
        opcodes[DIV] = LLVMUDiv;
        opcodes[MOD] = LLVMURem;
        opcodes[RSHIFT] = LLVMLShr;
        predicates[GT] = LLVMIntUGT;
        predicates[LT] = LLVMIntULT;
        predicates[GE] = LLVMIntUGE;
        predicates[LE] = LLVMIntULE;
    }
    Builder lmb = ucg.builder;
    Type type = inst->type;
    Value left = llvm_value(inst->left);
    Value right = llvm_value(inst->right);
    //     x = 1.5     left is the slot, right is the f32
    bool is_float = llvm_is_float(right);

    bool cond0 = is_float && float_opcodes[type];
    if (cond0)
        inst->elem = LLVMBuildBinOp(lmb, float_opcodes[type], left, right, "");
    else if (is_float && float_predicates[type])
        inst->elem = LLVMBuildFCmp(lmb, float_predicates[type], left, right, "");
    else if (!is_float && opcodes[type])
        inst->elem = LLVMBuildBinOp(lmb, opcodes[type], left, right, "");
    else if (!is_float && predicates[type])
        inst->elem = LLVMBuildICmp(lmb, predicates[type], left, right, "");
    else if (type == ASSIGN)
        inst->elem = LLVMBuildStore(lmb, right, left);
}

//     x as T
//
//     from \ to   bool        int              float
//     ---------   ---------   --------------   ----------------
//     int         x != 0      trunc / ext      sitofp / uitofp
//     float       x != 0.0    fptosi / fptoui  fpext / fptrunc
//     pointer     bitcast to the new pointer type
//
//     true as i32     1, not -1
bool same_ucg(Ucg *left, Ucg *right) {
    bool none = left == NULL || right == NULL;
    if (none)
        return left == right;
    if (left->type != right->type)
        return false;
    if (left->type == STRUCT || left->type == SPEC)
        return strcmp2(left->name, right->name);
    if (left->type == ARRAY)
        return same_ucg(left->item_type, right->item_type);
    if (left->type == REF)
        return same_ucg(left->to_ref, right->to_ref);
    bool is_num = left->type == INT || left->type == FLOAT;
    if (is_num)
        return left->bits == right->bits && (left->flags & UCG_UINT) == (right->flags & UCG_UINT);
    return true;
}

Ucg *find_assign(Ucg *right) {
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *fn = ucg.insts[i];
        bool is_fn = fn->type == FN_DEC && fn->name && strcmp2(fn->name, "operator=");
        bool has_two = is_fn && fn->params_count == 2;
        if (!has_two)
            continue;
        Ucg *want = fn->params[1]->data_type;
        if (same_ucg(want, right))
            return fn;
        bool is_ref = want && want->type == REF && same_ucg(want->to_ref, right);
        if (is_ref)
            return fn;
    }
    return NULL;
}

Ucg *find_struct_ucg(char *name) {
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_one = inst->type == STRUCT && inst->name && strcmp2(inst->name, name);
        if (is_one)
            return inst;
    }
    return NULL;
}

Ucg *ucg_deref_type(Ucg *type) {
    if (type == NULL)
        return NULL;
    if (type->type == REF)
        return type->to_ref;
    if (type->type == ARRAY)
        return type->item_type;
    return type;
}

Ucg *ucg_loaded_type(Ucg *at) {
    if (at == NULL)
        return NULL;
    if (includes(at->type, VAR, PARAM, GLOBAL, NULL))
        return at->data_type;
    if (at->type == DREF)
        return ucg_pointed(at->to_dref);
    if (at->type == FN_CALL && at->to_call)
        return at->to_call->ret;
    if (at->type == VAL_CREATE)
        return at->data_type;
    if (at->type == CAST)
        return at->to_type;
    if (at->type == ADDR)
        return ucg_loaded_type(at->left);
    if (at->type == DOT || at->type == ACCESS)
        return ucg_pointed(at);
    if (at->type == ARRAY_VALUE)
        return at->item_type;
    if (at->data_type)
        return at->data_type;
    if (at->left)
        return ucg_loaded_type(at->left);
    return NULL;
}

Ucg *ucg_pointed(Ucg *at) {
    if (at == NULL)
        return NULL;
    if (includes(at->type, VAR, PARAM, GLOBAL, NULL))
        return at->data_type;
    if (at->type == DREF || at->type == FN_CALL)
        return ucg_deref_type(ucg_loaded_type(at));
    if (at->type == ADDR) {
        Ucg *pointed = ucg_pointed(at->left);
        if (pointed)
            return pointed;
        return ucg_loaded_type(at->left);
    }
    if (at->type == DOT) {
        Ucg *base = ucg_pointed(at->left);
        if (base && base->type == REF)
            base = base->to_ref;
        int index = 0;
        if (at->right && at->right->value)
            index = atoi(at->right->value);
        //     spec Maybe     LLVM layout is { tag, room }, not the case list
        if (base && base->type == SPEC) {
            if (index == 0) {
                Ucg *tag = ucg_new(INT);
                tag->bits = 32;
                return tag;
            }
            return NULL;
        }
        if (base && index >= 0 && index < base->attrs_count)
            return base->attrs[index]->data_type;
        return NULL;
    }
    if (at->type == ACCESS) {
        Ucg *loaded = ucg_loaded_type(at->left);
        if (loaded && loaded->type == ARRAY)
            return loaded->item_type;
        Ucg *base = ucg_pointed(at->left);
        if (base == NULL)
            base = loaded;
        return ucg_deref_type(base);
    }
    if (at->type == CAST)
        return ucg_deref_type(at->to_type);
    if (at->type == ARRAY_VALUE)
        return at->item_type;
    if (at->type == VAL_CREATE)
        return ucg_deref_type(at->data_type);
    return ucg_deref_type(ucg_loaded_type(at));
}

TypeRef llvm_pointed_type(Ucg *at) {
    Ucg *pointed = ucg_pointed(at);
    if (pointed)
        return llvm_type(pointed);
    return LLVMInt32TypeInContext(ucg.ctx);
}

Value llvm_slot(Value value) {
    TypeRef type = LLVMTypeOf(value);
    Value slot = llvm_alloc(type, "");
    LLVMBuildStore(ucg.builder, value, slot);
    return slot;
}

Value llvm_slot_at(Ucg *at) {
    Value value = llvm_value(at);
    Ucg *pointed = ucg_pointed(at);
    bool is_struct = pointed && includes(pointed->type, STRUCT, SPEC, NULL);
    if (is_struct && LLVMGetTypeKind(LLVMTypeOf(value)) == LLVMPointerTypeKind)
        return value;
    return llvm_slot(value);
}

//     2     Windows needs the FILE * of stderr
Value llvm_stderr(void) {
    TypeRef i32 = LLVMInt32TypeInContext(ucg.ctx);
    Value two = LLVMConstInt(i32, 2, false);
    if (!WINDOWS_MACHINE)
        return two;
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef type = LLVMFunctionType(text, &i32, 1, false);
    return LLVMBuildCall2(ucg.builder, type, llvm_extern("__acrt_iob_func", type), &two, 1, "");
}

void llvm_fail(char *form, Value a, Value b) {
    Builder lmb = ucg.builder;
    Context ctx = ucg.ctx;
    TypeRef i32 = LLVMInt32TypeInContext(ctx);
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    TypeRef print_params[] = { WINDOWS_MACHINE ? text : i32, text };
    TypeRef print_type = LLVMFunctionType(i32, print_params, 2, true);
    Value print_fn = llvm_extern(WINDOWS_MACHINE ? "fprintf" : "dprintf", print_type);
    Value fmt_val = LLVMBuildGlobalStringPtr(lmb, form, "");
    Value args[] = { llvm_stderr(), fmt_val, a, b };
    LLVMBuildCall2(lmb, print_type, print_fn, args, 4, "");
    TypeRef abort_type = LLVMFunctionType(LLVMVoidTypeInContext(ctx), NULL, 0, false);
    Value abort_fn = llvm_extern("abort", abort_type);
    LLVMBuildCall2(lmb, abort_type, abort_fn, NULL, 0, "");
    LLVMBuildUnreachable(lmb);
}

//     size_t     i64 on x86_64, i32 on i686
TypeRef llvm_size_type(void) {
    return LLVMIntPtrTypeInContext(ucg.ctx, LLVMGetModuleDataLayout(ucg.module));
}

Value llvm_malloc(Value size) {
    TypeRef i64 = llvm_size_type();
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef alloc_type = LLVMFunctionType(text, &i64, 1, false);
    Value alloc_fn = llvm_extern("malloc", alloc_type);
    Value wide = size;
    if (LLVMGetTypeKind(LLVMTypeOf(size)) == LLVMIntegerTypeKind) {
        int bits = LLVMGetIntTypeWidth(LLVMTypeOf(size));
        int want = LLVMGetIntTypeWidth(i64);
        if (bits < want)
            wide = LLVMBuildZExt(ucg.builder, size, i64, "");
        else if (bits > want)
            wide = LLVMBuildTrunc(ucg.builder, size, i64, "");
    }
    return LLVMBuildCall2(ucg.builder, alloc_type, alloc_fn, &wide, 1, "");
}

void llvm_memcpy(Value dest, Value src, Value size) {
    LLVMBuildMemCpy(ucg.builder, dest, 1, src, 1, size);
}

Value llvm_string_text(Value str_ptr) {
    Ucg *pack = pack_ucg();
    bool cond0 = pack && pack->attrs_count;
    Ucg *found = NULL;
    if (cond0)
        found = pack->attrs[0]->data_type;
    TypeRef body = found ? llvm_type(found) : LLVMTypeOf(str_ptr);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 0, 0);
    Value path[2] = { zero, zero };
    Value data = LLVMBuildInBoundsGEP2(ucg.builder, body, str_ptr, path, 2, "");
    TypeRef arr = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    return LLVMBuildLoad2(ucg.builder, arr, data, "");
}

void llvm_set_string(Value str_ptr, Value text) {
    Ucg *bytes = ucg_new(ARRAY);
    bytes->item_type = ucg_new(INT);
    bytes->item_type->bits = 8;
    Ucg *fn = find_assign(bytes);
    if (fn == NULL)
        return;
    Value args[] = { str_ptr, text };
    LLVMBuildCall2(ucg.builder, fn->lltype, fn->elem, args, 2, "");
}

void llvm_copy_string(Value dest, Value src) {
    Ucg *pack = pack_ucg();
    bool cond0 = pack && pack->attrs_count;
    Ucg *str = NULL;
    if (cond0)
        str = pack->attrs[0]->data_type;
    if (str == NULL)
        return;
    llvm_copy_struct(dest, src, str);
}

void llvm_copy_struct(Value dest, Value src, Ucg *type) {
    Ucg *ref = ucg_new(REF);
    ref->to_ref = type;
    Ucg *fn = find_assign(ref);
    if (fn == NULL)
        fn = find_assign(type);
    if (fn) {
        Value args[] = { dest, src };
        LLVMBuildCall2(ucg.builder, fn->lltype, fn->elem, args, 2, "");
        return;
    }
    Value size = LLVMSizeOf(llvm_type(type));
    llvm_memcpy(dest, src, size);
}

void llvm_any_copy(Ucg *inst) {
    Builder lmb = ucg.builder;
    Ucg *any = pack_ucg();
    TypeRef type = llvm_type(any);
    Value src = llvm_slot_at(inst->left);
    Value dest = llvm_alloc(type, "any");
    LLVMBuildStore(lmb, LLVMConstNull(type), dest);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 0, 0);
    Value one = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 1, 0);
    Value two = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 2, 0);
    Value path0[2] = { zero, zero };
    Value path1[2] = { zero, one };
    Value path2[2] = { zero, two };
    Value dest_type = LLVMBuildInBoundsGEP2(lmb, type, dest, path0, 2, "");
    Value src_type = LLVMBuildInBoundsGEP2(lmb, type, src, path0, 2, "");
    llvm_copy_string(dest_type, src_type);
    Value dest_size = LLVMBuildInBoundsGEP2(lmb, type, dest, path1, 2, "");
    Value src_size = LLVMBuildInBoundsGEP2(lmb, type, src, path1, 2, "");
    TypeRef u64 = LLVMInt64TypeInContext(ucg.ctx);
    Value size = LLVMBuildLoad2(lmb, u64, src_size, "");
    LLVMBuildStore(lmb, size, dest_size);
    Value dest_data = LLVMBuildInBoundsGEP2(lmb, type, dest, path2, 2, "");
    Value src_data = LLVMBuildInBoundsGEP2(lmb, type, src, path2, 2, "");
    TypeRef ptr = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    Value from = LLVMBuildLoad2(lmb, ptr, src_data, "");
    Value buff = llvm_malloc(size);
    llvm_memcpy(buff, from, size);
    LLVMBuildStore(lmb, buff, dest_data);
    inst->elem = LLVMBuildLoad2(lmb, type, dest, "");
}

void llvm_any(Ucg *inst) {
    bool is_copy = inst->flags & UCG_PACK;
    if (is_copy) {
        llvm_any_copy(inst);
        return;
    }
    Builder lmb = ucg.builder;
    Ucg *any = pack_ucg();
    TypeRef type = llvm_type(any);
    Value dest = llvm_alloc(type, "any");
    LLVMBuildStore(lmb, LLVMConstNull(type), dest);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 0, 0);
    Value one = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 1, 0);
    Value two = LLVMConstInt(LLVMInt32TypeInContext(ucg.ctx), 2, 0);
    Value path0[2] = { zero, zero };
    Value path1[2] = { zero, one };
    Value path2[2] = { zero, two };
    Value name = LLVMBuildInBoundsGEP2(lmb, type, dest, path0, 2, "");
    Value text = LLVMBuildGlobalStringPtr(lmb, inst->value, "");
    llvm_set_string(name, text);
    TypeRef item = llvm_type(inst->right);
    Value size = LLVMSizeOf(item);
    Value wide = LLVMBuildZExtOrBitCast(lmb, size, LLVMInt64TypeInContext(ucg.ctx), "");
    Value at_size = LLVMBuildInBoundsGEP2(lmb, type, dest, path1, 2, "");
    LLVMBuildStore(lmb, wide, at_size);
    Value src = llvm_slot_at(inst->left);
    Value buff = llvm_malloc(wide);
    llvm_memcpy(buff, src, wide);
    Value at_data = LLVMBuildInBoundsGEP2(lmb, type, dest, path2, 2, "");
    LLVMBuildStore(lmb, buff, at_data);
    inst->elem = LLVMBuildLoad2(lmb, type, dest, "");
}

void llvm_any_cast(Ucg *inst) {
    Builder lmb = ucg.builder;
    Context ctx = ucg.ctx;
    Ucg *any = pack_ucg();
    TypeRef type = llvm_type(any);
    Value src = llvm_slot_at(inst->left);
    Value zero = LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0);
    Value two = LLVMConstInt(LLVMInt32TypeInContext(ctx), 2, 0);
    Value path0[2] = { zero, zero };
    Value path2[2] = { zero, two };
    Value name = LLVMBuildInBoundsGEP2(lmb, type, src, path0, 2, "");
    Value have = llvm_string_text(name);
    char *want_name = inst->name;
    if (want_name == NULL)
        want_name = "?";
    Value want = LLVMBuildGlobalStringPtr(lmb, want_name, "");
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    TypeRef cmp_args[] = { text, text };
    TypeRef cmp_type = LLVMFunctionType(LLVMInt32TypeInContext(ctx), cmp_args, 2, false);
    Value cmp_fn = llvm_extern("strcmp", cmp_type);
    Value args[] = { have, want };
    Value diff = LLVMBuildCall2(lmb, cmp_type, cmp_fn, args, 2, "");
    Value same = LLVMBuildICmp(lmb, LLVMIntEQ, diff, LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0), "");
    Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
    Bloc ok = LLVMAppendBasicBlockInContext(ctx, fn, "any.ok");
    Bloc bad = LLVMAppendBasicBlockInContext(ctx, fn, "any.bad");
    LLVMBuildCondBr(lmb, same, ok, bad);
    LLVMPositionBuilderAtEnd(lmb, bad);
    llvm_fail("%s as %s failed\n", have, want);
    LLVMPositionBuilderAtEnd(lmb, ok);
    Value data = LLVMBuildInBoundsGEP2(lmb, type, src, path2, 2, "");
    TypeRef ptr = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    Value buff = LLVMBuildLoad2(lmb, ptr, data, "");
    TypeRef to = llvm_type(inst->to_type);
    bool is_struct = inst->to_type->type == STRUCT || inst->to_type->type == SPEC;
    if (is_struct) {
        Value typed = LLVMBuildBitCast(lmb, buff, LLVMPointerType(to, 0), "");
        Value dest = llvm_alloc(to, "cast");
        LLVMBuildStore(lmb, LLVMConstNull(to), dest);
        llvm_copy_struct(dest, typed, inst->to_type);
        inst->elem = LLVMBuildLoad2(lmb, to, dest, "");
        return;
    }
    Value typed = LLVMBuildBitCast(lmb, buff, LLVMPointerType(to, 0), "");
    inst->elem = LLVMBuildLoad2(lmb, to, typed, "");
}

void llvm_cast(Ucg *inst) {
    bool from_any = inst->flags & UCG_PACK;
    if (from_any) {
        llvm_any_cast(inst);
        return;
    }
    Builder lmb = ucg.builder;
    Value value = llvm_value(inst->left);
    Ucg *to = inst->to_type;
    TypeRef type = llvm_type(to);
    if (LLVMGetTypeKind(LLVMTypeOf(value)) == LLVMPointerTypeKind) {
        inst->elem = LLVMBuildBitCast(lmb, value, type, "");
        return;
    }
    bool from_float = llvm_is_float(value);
    bool to_float = to->type == FLOAT;
    int bits = 0;
    if (!from_float)
        bits = LLVMGetIntTypeWidth(LLVMTypeOf(value));
    bool from_uint = bits == 1 || (inst->flags & UCG_UINT);
    bool to_bool = to->bits == 1 && bits != 1;

    bool cond0 = to_bool && from_float;
    bool cond1 = from_float && to_float;
    if (cond0) {
        Value zero = LLVMConstNull(LLVMTypeOf(value));
        inst->elem = LLVMBuildFCmp(lmb, LLVMRealUNE, value, zero, "");
    } else if (to_bool) {
        Value zero = LLVMConstNull(LLVMTypeOf(value));
        inst->elem = LLVMBuildICmp(lmb, LLVMIntNE, value, zero, "");
    } else if (cond1) {
        inst->elem = LLVMBuildFPCast(lmb, value, type, "");
    } else if (from_float) {
        OpCode op = (to->flags & UCG_UINT) ? LLVMFPToUI : LLVMFPToSI;
        inst->elem = LLVMBuildCast(lmb, op, value, type, "");
    } else if (to_float) {
        OpCode op = from_uint ? LLVMUIToFP : LLVMSIToFP;
        inst->elem = LLVMBuildCast(lmb, op, value, type, "");
    } else {
        inst->elem = LLVMBuildIntCast2(lmb, value, type, !from_uint, "");
    }
}

void llvm_start(void) {
    LLVMInitializeNativeTarget();
    LLVMInitializeNativeAsmPrinter();

    char *triple = target_triple();
    Target target;
    char *error = NULL;
    if (LLVMGetTargetFromTriple(triple, &target, &error)) {
        char *msg = fmt("no LLVM target for %s: %s", triple, error);
        assert_error_at(NULL, 0, 0, msg, NULL);
        LLVMDisposeMessage(triple);
        return;
    }

    ucg.ctx = LLVMContextCreate();
    ucg.module = LLVMModuleCreateWithNameInContext("ura", ucg.ctx);
    ucg.builder = LLVMCreateBuilderInContext(ucg.ctx);
    //     unset / -O0          None
    //     -O1                  Less
    //     -O3                  Aggressive
    //     -O / -O2 / -Os / -Oz Default
    CodeGenOptLevel level = LLVMCodeGenLevelNone;
    if (ura.opt == '1')
        level = LLVMCodeGenLevelLess;
    else if (ura.opt == '3')
        level = LLVMCodeGenLevelAggressive;
    else if (ura.opt && strchr2("2sz", ura.opt))
        level = LLVMCodeGenLevelDefault;
    ucg.machine = create_target_machine(target, triple, level);

    TargetData layout = LLVMCreateTargetDataLayout(ucg.machine);
    LLVMSetTarget(ucg.module, triple);
    LLVMSetModuleDataLayout(ucg.module, layout);
    LLVMDisposeTargetData(layout);
    LLVMDisposeMessage(triple);
    if ((ura.flags & URA_SAN))
        llvm_debug();
}

void llvm_finish(void) {
    if (ucg.ctx == NULL)
        return;
    if (ucg.debug)
        LLVMDisposeDIBuilder(ucg.debug);
    LLVMDisposeBuilder(ucg.builder);
    LLVMDisposeModule(ucg.module);
    LLVMDisposeTargetMachine(ucg.machine);
    LLVMContextDispose(ucg.ctx);
}

void llvm_debug(void) {
    Context ctx = ucg.ctx;
    Module mod = ucg.module;
    char *path = "ura";
    if (ura.paths_count > 0)
        path = ura.paths[0];
    char *slash = strrchr(path, '/');
    char *name = path;
    char *dir = ".";
    if (slash) {
        name = slash + 1;
        dir = fmt("%.*s", (int)(slash - path), path);
    }
    ucg.debug = LLVMCreateDIBuilder(mod);
    MetadataRef file = LLVMDIBuilderCreateFile(ucg.debug, name, strlen(name), dir, strlen(dir));
    ucg.unit = LLVMDIBuilderCreateCompileUnit(ucg.debug, LLVMDWARFSourceLanguageC99, file, "ura", 3, false, "", 0, 0, "", 0, LLVMDWARFEmissionFull, 0, false, false, "", 0, "", 0);
    MetadataRef dwarf = LLVMValueAsMetadata(LLVMConstInt(LLVMInt32TypeInContext(ctx), 4, false));
    MetadataRef version = LLVMValueAsMetadata(LLVMConstInt(LLVMInt32TypeInContext(ctx), LLVMDebugMetadataVersion(), false));
    LLVMAddModuleFlag(mod, LLVMModuleFlagBehaviorWarning, "Dwarf Version", 13, dwarf);
    LLVMAddModuleFlag(mod, LLVMModuleFlagBehaviorWarning, "Debug Info Version", 18, version);
}

void llvm_loc(Ucg *inst) {
    if (!(ura.flags & URA_SAN) || ucg.debug == NULL || inst->file == NULL || inst->line <= 0)
        return;
    ucgFile *file = inst->file;
    if (file->debug == NULL) {
        char *path = file->path ? file->path : "ura";
        char *slash = strrchr(path, '/');
        char *name = path;
        char *dir = ".";
        if (slash) {
            name = slash + 1;
            dir = fmt("%.*s", (int)(slash - path), path);
        }
        file->debug = LLVMDIBuilderCreateFile(ucg.debug, name, strlen(name), dir, strlen(dir));
    }
    if (inst->type == FN_DEC && inst->elem) {
        MetadataRef empty = LLVMDIBuilderCreateSubroutineType(ucg.debug, file->debug, NULL, 0, LLVMDIFlagZero);
        char *fn = inst->name ? inst->name : "fn";
        MetadataRef sub = LLVMDIBuilderCreateFunction(ucg.debug, file->debug, fn, strlen(fn), fn, strlen(fn), file->debug, inst->line, empty, false, true, inst->line, LLVMDIFlagZero, false);
        LLVMSetSubprogram(inst->elem, sub);
        ucg.scope = sub;
    }
    MetadataRef scope = ucg.scope ? ucg.scope : ucg.unit;
    MetadataRef loc = LLVMDIBuilderCreateDebugLocation(ucg.ctx, inst->line, 0, scope, NULL);
    LLVMSetCurrentDebugLocation2(ucg.builder, loc);
}



//     then:
//         return 1     block already ended
//     then:
//         x = 1        add "br to"
void llvm_leave(Bloc to) {
    Builder lmb = ucg.builder;
    Bloc at = LLVMGetInsertBlock(lmb);
    if (LLVMGetBasicBlockTerminator(at) == NULL)
        LLVMBuildBr(lmb, to);
}

//     entry:                     loop:
//         %x = alloca i32            store 0, %x
//         br loop                    ...
//
//     loop:
//         %x = alloca i32     stack grows each pass
Value llvm_alloc(TypeRef type, char *name) {
    Builder lmb = ucg.builder;
    Bloc at = LLVMGetInsertBlock(lmb);
    Bloc entry = LLVMGetEntryBasicBlock(LLVMGetBasicBlockParent(at));
    Value inst = LLVMGetFirstInstruction(entry);
    while (inst && LLVMIsAAllocaInst(inst))
        inst = LLVMGetNextInstruction(inst);
    if (inst)
        LLVMPositionBuilderBefore(lmb, inst);
    else
        LLVMPositionBuilderAtEnd(lmb, entry);
    Value slot = LLVMBuildAlloca(lmb, type, name);
    LLVMPositionBuilderAtEnd(lmb, at);
    return slot;
}

Value llvm_extern(char *name, TypeRef type) {
    Value fn = LLVMGetNamedFunction(ucg.module, name);
    if (fn == NULL)
        fn = LLVMAddFunction(ucg.module, name, type);
    return LLVMConstBitCast(fn, LLVMPointerType(type, 0));
}

//     $"x is {x}"
//
//     size = snprintf(NULL, 0, fmt, args...) + 1      how long will it be?
//     buff = malloc(size)
//     snprintf(buff, size, fmt, args...)              now write it
//
//     print(true)     True
void llvm_format(Ucg *inst) {
    Builder lmb = ucg.builder;
    TypeRef i32 = LLVMInt32TypeInContext(ucg.ctx);
    TypeRef i64 = llvm_size_type();
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef params[] = { text, i64, text };
    TypeRef print_type = LLVMFunctionType(i32, params, 3, true);
    TypeRef alloc_type = LLVMFunctionType(text, &i64, 1, false);
    Value print_fn = llvm_extern("snprintf", print_type);
    Value alloc_fn = llvm_extern("malloc", alloc_type);

    int count = inst->args_count + 3;
    Value *args = arena_alloc(count, sizeof(Value));
    args[0] = LLVMConstNull(text);
    args[1] = LLVMConstInt(i64, 0, 0);
    args[2] = LLVMBuildGlobalStringPtr(lmb, inst->value, "");
    for (int i = 0; i < inst->args_count; i++) {
        Value value = llvm_value(inst->args[i]);
        if (LLVMTypeOf(value) == LLVMInt1TypeInContext(ucg.ctx)) {
            Value yes = LLVMBuildGlobalStringPtr(lmb, "True", "");
            Value no = LLVMBuildGlobalStringPtr(lmb, "False", "");
            value = LLVMBuildSelect(lmb, value, yes, no, "");
        }
        args[i + 3] = value;
    }
    Value size = LLVMBuildCall2(lmb, print_type, print_fn, args, count, "");
    size = LLVMBuildAdd(lmb, size, LLVMConstInt(i32, 1, 0), "");
    args[1] = i64 == i32 ? size : LLVMBuildSExt(lmb, size, i64, "");
    args[0] = LLVMBuildCall2(lmb, alloc_type, alloc_fn, &args[1], 1, "");
    LLVMBuildCall2(lmb, print_type, print_fn, args, count, "");
    inst->elem = args[0];
}

void llvm_free(Ucg *inst) {
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ucg.ctx), 0);
    TypeRef type = LLVMFunctionType(LLVMVoidTypeInContext(ucg.ctx), &text, 1, false);
    Value value = llvm_value(inst->left);
    LLVMBuildCall2(ucg.builder, type, llvm_extern("free", type), &value, 1, "");
}

//     assert(ok)
//     assert(ok, "why")
//
//     br ok, assert.ok, assert.bad
//     assert.bad:
//         dprintf(2, "%s:%d: assertion failed\n", file, line)
//         abort()
//     assert.ok:
void llvm_assert(Ucg *inst) {
    Builder lmb = ucg.builder;
    Context ctx = ucg.ctx;
    Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
    Bloc ok = LLVMAppendBasicBlockInContext(ctx, fn, "assert.ok");
    Bloc bad = LLVMAppendBasicBlockInContext(ctx, fn, "assert.bad");
    LLVMBuildCondBr(lmb, llvm_value(inst->left), ok, bad);

    LLVMPositionBuilderAtEnd(lmb, bad);
    TypeRef i32 = LLVMInt32TypeInContext(ctx);
    TypeRef text = LLVMPointerType(LLVMInt8TypeInContext(ctx), 0);
    TypeRef print_params[] = { WINDOWS_MACHINE ? text : i32, text };
    TypeRef print_type = LLVMFunctionType(i32, print_params, 2, true);
    Value print_fn = llvm_extern(WINDOWS_MACHINE ? "fprintf" : "dprintf", print_type);

    char *path = "ura";
    bool has_file = inst->file && inst->file->path;
    if (has_file)
        path = relative_path(inst->file);
    Value file = LLVMBuildGlobalStringPtr(lmb, path, "");
    Value line = LLVMConstInt(i32, inst->line, false);
    char *form = "%s:%d: assertion failed\n";
    if (inst->value)
        form = "%s:%d: assertion failed: %s\n";
    Value fmt_val = LLVMBuildGlobalStringPtr(lmb, form, "");

    int count = 4;
    if (inst->value)
        count = 5;
    Value *args = arena_alloc(count, sizeof(Value));
    args[0] = llvm_stderr();
    args[1] = fmt_val;
    args[2] = file;
    args[3] = line;
    if (inst->value)
        args[4] = LLVMBuildGlobalStringPtr(lmb, inst->value, "");
    LLVMBuildCall2(lmb, print_type, print_fn, args, count, "");

    TypeRef abort_type = LLVMFunctionType(LLVMVoidTypeInContext(ctx), NULL, 0, false);
    Value abort_fn = llvm_extern("abort", abort_type);
    LLVMBuildCall2(lmb, abort_type, abort_fn, NULL, 0, "");
    LLVMBuildUnreachable(lmb);
    LLVMPositionBuilderAtEnd(lmb, ok);
}

//     walk 1   add every fn and proto
//     walk 2   one ucg line at a time
//
//     t0 = load x      inst->elem = the load
//     t1 = add t0, 1   llvm_value(t0) gives that load
//
//     if:          make "end"
//     then t0:     br t0, then, next
//     else:        br end
//     end          br end
//
//     while:       br loop
//     break        br end
//     continue     br loop
//     end          br loop

void llvm_compile(void) {
    Module mod = ucg.module;
    Context ctx = ucg.ctx;
    Builder lmb = ucg.builder;
    bool main_returns_zero = 0;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *fn = ucg.insts[i];
        bool cond0 = includes(fn->type, FN_DEC, PROTO, NULL);
        if (!cond0)
            continue;
        int count = fn->params_count;
        TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
        for (int j = 0; j < count; j++) {
            types[j] = llvm_type(fn->params[j]->data_type);
            if (fn->params[j]->flags & UCG_C_WIDTH)
                types[j] = c_width_type(fn->params[j]->data_type);
        }
        //     ura::argc     main becomes main(i32 argc, i8** argv)
        bool is_main = fn->name && strcmp2(fn->name, "main");
        bool wants_args = is_main && (ura.flags & URA_ARGS) && count == 0;
        if (wants_args) {
            TypeRef i8 = LLVMInt8TypeInContext(ctx);
            types = arena_alloc(3, sizeof(TypeRef));
            types[0] = LLVMInt32TypeInContext(ctx);
            types[1] = LLVMPointerType(LLVMPointerType(i8, 0), 0);
            count = 2;
        }
        //     fn main():     the process status is i32, so a void main returns 0
        TypeRef ret = llvm_type(fn->ret);
        if (is_main && fn->ret && fn->ret->type == VOID)
            ret = LLVMInt32TypeInContext(ctx);
        if (fn->flags & UCG_C_WIDTH)
            ret = c_width_type(fn->ret);
        fn->lltype = LLVMFunctionType(ret, types, count, (fn->flags & UCG_VARG));
        fn->elem = LLVMAddFunction(mod, fn->name, fn->lltype);
        if (fn->type == PROTO)
            set_c_convention(fn);
    }

    //     struct Window: ... 40 bytes     bodies first
    //     spec Promise: Window            room after Window has a size
    //         String 32     layout Window first, or the room is too small
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        if (inst->type != STRUCT)
            continue;
        int count = inst->attrs_count;
        TypeRef *types = arena_alloc(count + 1, sizeof(TypeRef));
        for (int j = 0; j < count; j++)
            types[j] = llvm_type(inst->attrs[j]->data_type);
        LLVMStructSetBody(llvm_type(inst), types, count, 0);
    }
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        if (inst->type != SPEC)
            continue;
        //     spec Shape:
        //         circle(f32)            4
        //         rect(f32, f32)         8
        //     Shape  ->  { i32 tag, [2 x i32] room }
        TargetData data = LLVMGetModuleDataLayout(mod);
        unsigned long long size = 0;
        unsigned align = 1;
        for (int j = 0; j < inst->attrs_count; j++) {
            TypeRef one = llvm_type(inst->attrs[j]);
            unsigned long long bytes = LLVMABISizeOfType(data, one);
            unsigned need = LLVMABIAlignmentOfType(data, one);
            if (bytes > size)
                size = bytes;
            if (need > align)
                align = need;
        }
        TypeRef word = LLVMIntTypeInContext(ctx, align * 8);
        TypeRef room = LLVMArrayType(word, (size + align - 1) / align);
        TypeRef types[] = { LLVMInt32TypeInContext(ctx), room };
        LLVMStructSetBody(llvm_type(inst), types, 2, 0);
    }

    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        llvm_loc(inst);
        // clang-format off
        switch (inst->type) {
        case STRUCT: case SPEC:
            break;
        case FN_DEC: {
            Bloc entry = LLVMAppendBasicBlockInContext(ctx, inst->elem, "entry");
            LLVMPositionBuilderAtEnd(lmb, entry);
            //     fn add(n i32) i32:
            //         n = 5
            //     entry:
            //         %n = alloca i32
            //         store %0, %n
            //         store 5, %n
            for (int j = 0; j < inst->params_count; j++) {
                Ucg *param = inst->params[j];
                TypeRef type = llvm_type(param->data_type);
                param->elem = llvm_alloc(type, param->name);
                LLVMBuildStore(lmb, LLVMGetParam(inst->elem, j), param->elem);
            }
            //     store %argc, @ura.argc
            //     store %argv, @ura.argv
            bool is_main = inst->name && strcmp2(inst->name, "main");
            bool wants_args = is_main && (ura.flags & URA_ARGS) && inst->params_count == 0;
            main_returns_zero = is_main && inst->ret && inst->ret->type == VOID;
            if (wants_args) {
                LLVMBuildStore(lmb, LLVMGetParam(inst->elem, 0), ucg.argc_gb->elem);
                LLVMBuildStore(lmb, LLVMGetParam(inst->elem, 1), ucg.argv_gb->elem);
            }
            break;
        }
        case FN_CALL: {
            Ucg *fn = inst->to_call;
            int count = inst->args_count;
            Value *args = arena_alloc(count + 1, sizeof(Value));
            for (int j = 0; j < count; j++) {
                args[j] = llvm_value(inst->args[j]);
                bool cond1 = fn->type == PROTO && j < fn->params_count;
                bool cond2 = cond1 && (fn->params[j]->flags & UCG_C_WIDTH);
                if (cond2)
                    args[j] = LLVMBuildIntCast2(lmb, args[j], c_width_type(fn->params[j]->data_type), false, "");
            }
            TypeRef fty = fn->lltype;
            Value callee = fn->elem;
            //     f(1)     to_call is fn(i32) i32, fn_val is the pointer
            if (fn->type == FN_TYPE) {
                fty = llvm_fn_type(fn);
                callee = inst->fn_val->elem;
            }
            inst->elem = LLVMBuildCall2(lmb, fty, callee, args, count, "");
            if (fn->type == PROTO)
                LLVMSetInstructionCallConv(inst->elem, LLVMGetFunctionCallConv(callee));
            if (fn->type == PROTO && (fn->flags & UCG_C_WIDTH))
                inst->elem = LLVMBuildIntCast2(lmb, inst->elem, llvm_type(fn->ret), !(fn->ret->flags & UCG_UINT), "");
            break;
        }
        case RETURN: {
            if (inst->to_ret)
                LLVMBuildRet(lmb, llvm_value(inst->to_ret));
            else if (main_returns_zero)
                LLVMBuildRet(lmb, LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0));
            else
                LLVMBuildRetVoid(lmb);
            break;
        }
        case GLOBAL: {
            TypeRef type = llvm_type(inst->data_type);
            inst->elem = LLVMAddGlobal(mod, type, inst->name);
            LLVMSetInitializer(inst->elem, LLVMConstNull(type));
            if (inst->flags & UCG_TLS)
                LLVMSetThreadLocal(inst->elem, 1);
            break;
        }
        case VAR: {
            TypeRef type = llvm_type(inst->data_type);
            inst->elem = llvm_alloc(type, inst->name);
            //     x i32     starts at 0
            if (!(inst->flags & UCG_SET))
                LLVMBuildStore(lmb, LLVMConstNull(type), inst->elem);
            break;
        }
        case DREF: {
            Ucg *var = inst->to_dref;
            TypeRef type = llvm_pointed_type(var);
            inst->name = "";
            if (var->name)
                inst->name = var->name;
            inst->elem = LLVMBuildLoad2(lmb, type, var->elem, inst->name);
            break;
        }
        //     p.y     ->  gep p, 0, 1     address of attribute 1
        //     arr[i]  ->  gep arr, i      address of item i
        case DOT: {
            Value base = llvm_value(inst->left);
            TypeRef type = llvm_pointed_type(inst->left);
            Value zero = LLVMConstInt(LLVMInt32TypeInContext(ctx), 0, 0);
            Value path[2] = { zero, llvm_value(inst->right) };
            inst->elem = LLVMBuildInBoundsGEP2(lmb, type, base, path, 2, inst->name);
            break;
        }
        case ACCESS: {
            Value base = llvm_value(inst->left);
            Value at = llvm_value(inst->right);
            Ucg *loaded = ucg_loaded_type(inst->left);
            Ucg *item_type = NULL;
            if (loaded && loaded->type == ARRAY)
                item_type = loaded->item_type;
            if (item_type == NULL)
                item_type = ucg_deref_type(ucg_pointed(inst->left));
            TypeRef item = item_type ? llvm_type(item_type) : LLVMInt32TypeInContext(ctx);
            inst->elem = LLVMBuildInBoundsGEP2(lmb, item, base, &at, 1, inst->name);
            break;
        }
        case ADDR: inst->elem = llvm_value(inst->left); break;
        case ARRAY_VALUE: {
            TypeRef item = llvm_type(inst->item_type);
            //     []     null pointer
            if (inst->items_count == 0) {
                inst->elem = LLVMConstNull(LLVMPointerType(item, 0));
                break;
            }
            if (inst->value) {
                int size = (int)strlen(inst->value);
                Value bytes = LLVMConstStringInContext(ctx, inst->value, size, 0);
                Value global = LLVMAddGlobal(mod, LLVMTypeOf(bytes), "str");
                LLVMSetInitializer(global, bytes);
                LLVMSetLinkage(global, LLVMPrivateLinkage);
                inst->elem = LLVMConstBitCast(global, LLVMPointerType(item, 0));
                break;
            }
            TypeRef type = LLVMArrayType(item, inst->items_count);
            Value slot = llvm_alloc(type, "");
            TypeRef int32 = LLVMInt32TypeInContext(ctx);
            Value zero = LLVMConstInt(int32, 0, 0);
            for (int j = 0; j < inst->items_count; j++) {
                Value path[2] = { zero, LLVMConstInt(int32, j, 0) };
                Value at = LLVMBuildInBoundsGEP2(lmb, type, slot, path, 2, "");
                LLVMBuildStore(lmb, llvm_value(inst->items[j]), at);
            }
            Value path[2] = { zero, zero };
            inst->elem = LLVMBuildInBoundsGEP2(lmb, type, slot, path, 2, "");
            break;
        }
        case ADD: case SUB: case MUL: case DIV: case MOD:
        case BAND: case BOR: case BXOR: case LSHIFT: case RSHIFT:
        case EQ: case NQ: case GT: case LT: case GE: case LE:
        case AND: case OR: case ASSIGN: llvm_op(inst); break;
        case NEG: {
            Value value = llvm_value(inst->left);
            if (llvm_is_float(value))
                inst->elem = LLVMBuildFNeg(lmb, value, "");
            else
                inst->elem = LLVMBuildNeg(lmb, value, "");
            break;
        }
        case NOT: case BNOT: {
            inst->elem = LLVMBuildNot(lmb, llvm_value(inst->left), "");
            break;
        }
        case SIZEOF: {
            inst->elem = LLVMSizeOf(llvm_type(inst->left));
            break;
        }
        case CAST: llvm_cast(inst); break;
        case ANY: llvm_any(inst); break;
        case FORMAT: llvm_format(inst); break;
        case FREE: llvm_free(inst); break;
        case ASSERT: llvm_assert(inst); break;
        case IF: {
            Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
            inst->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "end");
            break;
        }
        case THEN: {
            Ucg *head = inst->base;
            Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
            Bloc then = LLVMAppendBasicBlockInContext(ctx, fn, "then");
            Bloc other = head->bloc;
            Ucg *next = inst->next;
            if (next) {
                char *name = "else";
                if (next->type == ELIF)
                    name = "elif";
                next->bloc = LLVMAppendBasicBlockInContext(ctx, fn, name);
                other = next->bloc;
            }
            LLVMBuildCondBr(lmb, llvm_value(inst->cond), then, other);
            LLVMPositionBuilderAtEnd(lmb, then);
            break;
        }
        case ELIF: case ELSE: {
            llvm_leave(inst->base->bloc);
            LLVMPositionBuilderAtEnd(lmb, inst->bloc);
            break;
        }
        case ENDIF: {
            Bloc end = inst->base->bloc;
            llvm_leave(end);
            //     then / else     then end, top to bottom
            LLVMMoveBasicBlockAfter(end, LLVMGetInsertBlock(lmb));
            LLVMPositionBuilderAtEnd(lmb, end);
            break;
        }
        case LOOP: {
            Value fn = LLVMGetBasicBlockParent(LLVMGetInsertBlock(lmb));
            Bloc loop = LLVMAppendBasicBlockInContext(ctx, fn, "loop");
            inst->bloc = LLVMAppendBasicBlockInContext(ctx, fn, "end");
            inst->caller_bloc = loop;
            LLVMBuildBr(lmb, loop);
            LLVMPositionBuilderAtEnd(lmb, loop);
            break;
        }
        case ENDLOOP: {
            Ucg *head = inst->base;
            llvm_leave(head->caller_bloc);
            LLVMMoveBasicBlockAfter(head->bloc, LLVMGetInsertBlock(lmb));
            LLVMPositionBuilderAtEnd(lmb, head->bloc);
            break;
        }
        case BRK: LLVMBuildBr(lmb, inst->base->bloc); break;
        case CNT: LLVMBuildBr(lmb, inst->base->caller_bloc); break;
        default:     break;
        }
        // clang-format on
    }
    if (ucg.debug)
        LLVMDIBuilderFinalize(ucg.debug);
}

char *llvm_text(void) {
    char *ir = LLVMPrintModuleToString(ucg.module);
    char *text = fmt("%s", ir);
    LLVMDisposeMessage(ir);
    return text;
}

void llvm_verify(void) {
    char *err = NULL;
    bool bad = LLVMVerifyModule(ucg.module, LLVMReturnStatusAction, &err);
    if (bad) {
        char *msg = err ? err : "invalid LLVM module";
        assert_error_at(NULL, 0, 0, fmt("LLVM verify failed: %s", msg), NULL);
    }
    if (err)
        LLVMDisposeMessage(err);
}

bool ucg_lib_file(char *file, char *name) {
    char *prefix = fmt("lib%s", name);
    size_t len = strlen(prefix);
    size_t nlen = strlen(name);
    bool named = strncmp2(file, prefix, len) && (file[len] == '.' || file[len] == '-');
    bool bare = strncmp2(file, name, nlen) && (file[nlen] == '.' || file[nlen] == '-');
    if (!named && !bare)
        return false;
    return strstr(file, ".so") || strstr(file, ".dylib") || strstr(file, ".dll");
}

char *ucg_find_lib_in(char *dir, char *name) {
    DIR *d = dir ? opendir(dir) : NULL;
    if (d == NULL)
        return NULL;
    char *found = NULL;
    for (struct dirent *entry = readdir(d); entry && !found; entry = readdir(d)) {
        char *file = entry->d_name;
        if (!ucg_lib_file(file, name))
            continue;
        found = fmt("%s/%s", dir, file);
    }
    closedir(d);
    return found;
}

//     "12.0.1"     12
int llvm_major(char *text, int start) {
    int major = 0;
    bool started = false;
    for (int i = start; text[i]; i++) {
        bool is_digit = text[i] >= '0' && text[i] <= '9';
        if (is_digit) {
            started = true;
            major = major * 10 + (text[i] - '0');
        } else if (started) {
            break;
        }
    }
    return major;
}

bool ucg_llvm_name_ok(char *name) {
    char *want = getenv("LLVM_VERSION");
    if (want == NULL)
        return true;
    if (want[0] == 0)
        return true;
    if (!strncmp2(name, "LLVM", 4))
        return true;
    if (name[4] == 0)
        return true;
    if (name[4] != '-')
        return true;
    return llvm_major(name, 5) == llvm_major(want, 0);
}

//     /usr/bin     llvm-config-18
//     /usr/lib     llvm-18/bin/llvm-config     libLLVM.so.22.1
//     static LLVM  keeps its llvm-config path
void ucg_scan_llvm(char *dir) {
    DIR *d = opendir(dir);
    if (d == NULL)
        return;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        char *file = entry->d_name;
        char *config = fmt("%s/%s", dir, file);
        char *path = NULL;
        int major = 0;
        if (strncmp2(file, "libLLVM", 7) && ucg_lib_file(file, "LLVM")) {
            major = llvm_major(file, 7);
            path = config;
        } else {
            if (!strncmp2(file, "llvm-config", 11)) {
                bool is_home = strncmp2(file, "llvm-", 5) || strncmp2(file, "llvm@", 5);
                if (!is_home && !includes2(file, "llvm", "LLVM", NULL))
                    continue;
                config = fmt("%s/bin/llvm-config%s", config, EXE_EXTENSION);
            }
            if (access(config, F_OK) != 0)
                continue;
            major = llvm_major(shell_line(fmt("\"%s\" --version", config)), 0);
        }
        bool known = major <= 0;
        for (int i = 0; i < ucg.llvms_count && !known; i++)
            known = ucg.llvm_majors[i] == major;
        if (known)
            continue;
        if (path == NULL) {
            char *lib = shell_line(fmt("\"%s\" --libdir", config));
            path = ucg_find_lib_in(lib, fmt("LLVM-%d", major));
            if (path == NULL)
                path = ucg_find_lib_in(WINDOWS_MACHINE ? dirname2(config) : lib, "LLVM");
            int got = path ? llvm_major(folder_name(path), 0) : 0;
            if (got && got != major)
                path = NULL;
            char *core = fmt("%s/%s", lib, WINDOWS_MACHINE ? "LLVMCore.lib" : "libLLVMCore.a");
            if (path == NULL && access(core, F_OK) == 0)
                path = config;
        }
        if (path == NULL)
            continue;
        append(ucg.llvms, path);
        append(ucg.llvm_majors, major);
    }
    closedir(d);
}

char *ucg_find_lib(char *name, ucgFile *file) {
    if (!ucg_llvm_name_ok(name))
        return NULL;
    char **dirs = library_folders();
    bool is_llvm = strcmp2(name, "LLVM") || (strncmp2(name, "LLVM-", 5) && isdigit(name[5]));
    char *pinned = getenv("LLVM_VERSION");
    if (is_llvm && name[4] == 0 && pinned && pinned[0])
        name = fmt("LLVM-%d", llvm_major(pinned, 0));
    //     sqlite/bindings/_.ura     sqlite/native/libsqlite3.so
    char *from[] = {file ? file->path : "<none>", ura.paths_count ? realpath2(ura.paths[0]) : "<none>"};
    for (int i = 0; i < 2; i++) {
        if (from[i][0] == '<')
            continue;
        char *dir = dirname2(from[i]);
        while (!includes2(dir, home2(), dirname2(dir), NULL)) {
            char *path = ucg_find_lib_in(fmt("%s/native", dir), name);
            if (path)
                return path;
            bool is_root = access(fmt("%s/ura.lock", dir), F_OK) == 0 || access(fmt("%s/native.sh", dir), F_OK) == 0;
            if (is_root || access(fmt("%s/.git", dir), F_OK) == 0)
                break;
            dir = dirname2(dir);
        }
    }
    if (is_llvm && !ucg.llvms_read) {
        ucg.llvms_read = true;
        char *path = getenv("PATH");
        for (char *at = path ? fmt("%s", path) : ""; at[0];) {
            char *end = strchr(at, PATH_SEPARATOR);
            if (end)
                *end = 0;
            ucg_scan_llvm(at);
            if (end == NULL)
                break;
            at = end + 1;
        }
        char *homes[] = {fmt("%s/.local/opt", home2()), fmt("%s/.local/bin", home2()), "/usr/local",
                         "/usr/local/opt", "/opt/homebrew/opt", "/opt/local/libexec", "/opt",
                         "C:/Program Files"};
        for (size_t i = 0; i < sizeof(homes) / sizeof(*homes); i++)
            ucg_scan_llvm(homes[i]);
        for (int i = 0; dirs[i]; i++)
            ucg_scan_llvm(dirs[i]);
    }
    if (is_llvm) {
        int want = name[4] == '-' ? llvm_major(name, 5) : 0;
        int pick = -1;
        for (int i = 0; i < ucg.llvms_count; i++) {
            int major = ucg.llvm_majors[i];
            if (want && major != want)
                continue;
            if (pick < 0 || major > ucg.llvm_majors[pick])
                pick = i;
        }
        return pick < 0 ? NULL : ucg.llvms[pick];
    }
    return find_system_library(name);
}

void ucg_link(char *path) {
    append(ucg.libs, path);
}

void llvm_link(char *name) {
    char *object = fmt("%s.o", name);
    char *error = NULL;

    bool failed = LLVMTargetMachineEmitToFile(ucg.machine, ucg.module, object, LLVMObjectFile, &error);
    if (failed) {
        assert_error_at(NULL, 0, 0, fmt("can't write %s: %s", object, error), NULL);
        return;
    }

    char **argv = link_command(object, name);
    int status = argv ? run_cmd(argv, "-") : 0;
    remove(object);

    if (status != 0)
        assert_error_at(NULL, 0, 0, fmt("linking %s failed", name), NULL);
}

// OPTIMIZE
//     live()   uses Point     Point stays
//     &Point                  Point stays
//     Point[]                 Point stays
void keep_type(Ucg *type) {
    if (type == NULL)
        return;
    Type kind = type->type;
    bool is_agg = includes(kind, STRUCT, SPEC, NULL);
    bool is_wrap = includes(kind, ARRAY, REF, NULL);
    if (!is_agg && !is_wrap)
        return;
    if (is_agg && type->used)
        return;
    if (is_agg)
        type->used = 1;
    if (kind == REF)
        keep_type(type->to_ref);
    if (kind == ARRAY)
        keep_type(type->item_type);
    for (int i = 0; i < type->attrs_count; i++) {
        Ucg *attr = type->attrs[i];
        if (attr->type == VAR)
            keep_type(attr->data_type);
        if (attr->type != VAR)
            keep_type(attr);
    }
}

//     fn unused():          gone, and the struct only it used
//     fn main():
//         live()            live stays
//     no main               keep every inst
void ucg_optimize(void) {
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_fn = includes(inst->type, FN_DEC, PROTO, NULL);
        if (is_fn)
            inst->used = 0;
    }
    Ucg *entry = NULL;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_main = inst->type == FN_DEC && inst->name;
        is_main = is_main && strcmp2(inst->name, "main");
        if (is_main)
            entry = inst;
    }
    if (entry == NULL)
        return;
    expand(Ucg *, seen);
    zero_init(seen);
    append(seen, entry);
    entry->used = 1;
    while (seen_count) {
        Ucg *fn = seen[--seen_count];
        bool is_proto = fn->type == PROTO;
        if (is_proto)
            continue;
        bool inside = false;
        for (int i = 0; i < ucg.insts_count; i++) {
            Ucg *inst = ucg.insts[i];
            if (inst == fn) {
                inside = true;
                continue;
            }
            if (!inside)
                continue;
            if (inst->type == END)
                break;
            bool is_call = inst->type == FN_CALL && inst->to_call;
            bool is_direct = is_call && includes(inst->to_call->type, FN_DEC, PROTO, NULL);
            bool is_new = is_direct && inst->to_call->used == 0;
            if (is_new) {
                inst->to_call->used = 1;
                append(seen, inst->to_call);
            }
            //     apply(square, 3)     square stays
            for (int j = 0; is_call && j < inst->args_count; j++) {
                Ucg *arg = inst->args[j];
                bool is_fn = arg && includes(arg->type, FN_DEC, PROTO, NULL);
                if (is_fn && arg->used == 0) {
                    arg->used = 1;
                    append(seen, arg);
                }
            }
            // g = square
            bool is_assign = inst->type == ASSIGN && inst->right;
            is_assign = is_assign && includes(inst->right->type, FN_DEC, PROTO, NULL);
            if (is_assign && inst->right->used == 0) {
                inst->right->used = 1;
                append(seen, inst->right);
            }
            //     job as i8[]     CAST keeps the fn alive
            bool is_cast = inst->type == CAST && inst->left;
            is_cast = is_cast && includes(inst->left->type, FN_DEC, PROTO, NULL);
            bool is_cast_new = is_cast && inst->left->used == 0;
            if (is_cast_new) {
                inst->left->used = 1;
                append(seen, inst->left);
            }
        }
    }
    int count = 0;
    bool skip = false;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_dead = inst->type == FN_DEC && inst->used == 0;
        if (is_dead)
            skip = true;
        bool is_end = skip && inst->type == END;
        if (is_end)
            skip = false;
        bool is_proto = inst->type == PROTO && inst->used == 0;
        bool drop = skip || is_dead || is_end || is_proto;
        if (!drop)
            ucg.insts[count++] = inst;
    }
    ucg.insts_count = count;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        if (inst->type == GLOBAL)
            inst->used = 0;
    }
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_decl = includes(inst->type, GLOBAL, FN_DEC, PROTO, STRUCT, SPEC, NULL);
        if (is_decl)
            continue;
        bool is_pack = includes(inst->type, FN_CALL, FORMAT, ARRAY_VALUE, NULL);
        bool is_store = inst->type == ASSIGN && inst->left;
        is_store = is_store && inst->left->type == GLOBAL;
        Ucg *left = NULL;
        if (!is_pack)
            left = inst->left;
        if (is_store)
            left = NULL;
        bool is_left = left && left->type == GLOBAL;
        if (is_left)
            left->used = 1;
        Ucg *right = NULL;
        if (!is_pack)
            right = inst->right;
        bool is_right = right && right->type == GLOBAL;
        if (is_right)
            right->used = 1;
        bool is_call = includes(inst->type, FN_CALL, FORMAT, NULL);
        for (int j = 0; is_call && j < inst->args_count; j++) {
            Ucg *arg = inst->args[j];
            bool is_arg = arg && arg->type == GLOBAL;
            if (is_arg)
                arg->used = 1;
        }
        bool is_array = inst->type == ARRAY_VALUE;
        for (int j = 0; is_array && j < inst->items_count; j++) {
            Ucg *item = inst->items[j];
            bool is_item = item && item->type == GLOBAL;
            if (is_item)
                item->used = 1;
        }
        bool is_branch = includes(inst->type, IF, THEN, ELIF, NULL);
        bool is_cond = is_branch && inst->cond && inst->cond->type == GLOBAL;
        if (is_cond)
            inst->cond->used = 1;
        bool is_ret = inst->type == RETURN && inst->to_ret;
        is_ret = is_ret && inst->to_ret->type == GLOBAL;
        if (is_ret)
            inst->to_ret->used = 1;
        bool is_fn_val = inst->fn_val && inst->fn_val->type == GLOBAL;
        if (is_fn_val)
            inst->fn_val->used = 1;
    }
    count = 0;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool drop_gb = inst->type == GLOBAL && inst->used == 0;
        bool drop_store = inst->type == ASSIGN && inst->left;
        drop_store = drop_store && inst->left->type == GLOBAL;
        drop_store = drop_store && inst->left->used == 0;
        bool drop = drop_gb || drop_store;
        if (!drop)
            ucg.insts[count++] = inst;
    }
    ucg.insts_count = count;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_agg = includes(inst->type, STRUCT, SPEC, NULL);
        if (is_agg)
            inst->used = 0;
    }
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_fn = includes(inst->type, FN_DEC, PROTO, NULL);
        if (is_fn) {
            keep_type(inst->ret);
            for (int j = 0; j < inst->params_count; j++)
                keep_type(inst->params[j]->data_type);
        }
        bool is_value = includes(inst->type, GLOBAL, VAR, VAL_CREATE, NULL);
        if (is_value)
            keep_type(inst->data_type);
        if (inst->type == CAST)
            keep_type(inst->to_type);
        if (inst->type == ARRAY_VALUE)
            keep_type(inst->item_type);
        if (inst->type == SIZEOF)
            keep_type(inst->left);
    }
    count = 0;
    for (int i = 0; i < ucg.insts_count; i++) {
        Ucg *inst = ucg.insts[i];
        bool is_agg = includes(inst->type, STRUCT, SPEC, NULL);
        bool drop = is_agg && inst->used == 0;
        if (!drop)
            ucg.insts[count++] = inst;
    }
    ucg.insts_count = count;
}

// ERRORS
//     error: 'operator clean' takes one &Struct and returns nothing or Status
//     at test.ura:7:1
//       |
//     7 | operator clean(value &Box) i32:
//       | ^^^^^^^^
//     help: write it like: operator clean (value &Vec):
//
//     buff   ...\n operator clean...\n ...
//                 ^s1    ^s        ^e   ^e1
//     7 | operator clean(value &Box) i32:
//       | ^^^^^^^^
void ucg_report_errors(void) {
    if (ucg.errors_count == 0)
        return;
    for (int i = 0; i < ucg.errors_count; i++) {
        UcgError *error = &ucg.errors[i];
        eprint("%s: %s\n", RED("error"), error->msg);
        if (error->file == NULL)
            goto show_help;

        char *path = relative_path(error->file);

        char *buff = error->file->buff;
        int s = error->s;
        int e = error->e;
        if (e <= s)
            e = s + 1;
        int line = 1;
        for (int j = 0; j < s; j++)
            line += buff[j] == '\n';
        int s1 = s;
        while (true) {
            bool cond0 = s1 > 0 && buff[s1 - 1] != '\n';
            if (!cond0) break;
            s1--;
        }
        int e1 = s;
        while (true) {
            bool cond1 = buff[e1] && buff[e1] != '\n';
            if (!cond1) break;
            e1++;
        }
        int col = s - s1;
        int width = snprintf(NULL, 0, "%d", line);

        eprint("at %s:%d:%d\n", path, line, col + 1);
        eprint("%*s |\n", width, "");
        eprint("%d | %.*s\n", line, e1 - s1, buff + s1);
        eprint("%*s | %*s", width, "", col, "");
        for (int j = s; j < e; j++)
            eprint(RED("^"));
        eprint("\n");

    show_help:
        if (error->help)
            eprint("%s: %s\n", CYAN("help"), error->help);
    }

    char *plural = "";
    if (ucg.errors_count > 1)
        plural = "s";
    eprint(RED("aborting") " due to %d error%s\n", (int)ucg.errors_count, plural);
    exit(1);
}
