#include "./header.h"

// ANALYZE
Node *new_type(Type type, int bits, bool is_uint) {
    Token *token = copy_token(NULL, type);
    token->bits = bits;
    token->flags |= TOKEN_TYPE;
    FLAG_PUT(token->flags, TOKEN_UINT, is_uint);
    return new_node(token);
}

Node *bool_type(void) {
    return new_type(INT, 1, true);
}

bool is_any(Node *type) {
    bool cond0 = type && ura.pack_type;
    if (!cond0)
        return false;
    bool cond1 = type->token->type == STRUCT;
    if (!cond1)
        return false;
    bool cond2 = type->declared && type->declared == ura.pack_type;
    if (cond2)
        return true;
    bool cond3 = type->token->name && ura.pack_type->token->name;
    bool cond4 = cond3 && strcmp2(type->token->name, ura.pack_type->token->name);
    return cond4;
}

Node *any_type(void) {
    Node *type = new_type(STRUCT, 0, false);
    if (ura.pack_type) {
        type->token->name = ura.pack_type->token->name;
        type->declared = ura.pack_type;
    }
    return type;
}

Ucg *pack_ucg(void) {
    if (ura.pack_type == NULL)
        return NULL;
    return ura.pack_type->token->ucg;
}

bool assign_on(Node *at, Node *to, Node *from) {
    bool cond0 = at == NULL;
    if (cond0)
        return false;
    for (int i = 0; i < at->children_count; i++) {
        Node *fn = at->children[i];
        bool cond1 = fn->token->type == FN_DEC;
        bool cond2 = cond1 && fn->token->name;
        bool cond3 = cond2 && strcmp2(fn->token->name, "operator=");
        bool cond4 = cond3 && fn->params_count == 2;
        if (cond4) {
            Node *left = fn->params[0]->data_type;
            Node *right = fn->params[1]->data_type;
            bool cond5 = left && left->token->type == REF;
            if (cond5)
                left = left->data_type;
            bool cond6 = right && right->token->type == REF;
            if (cond6)
                right = right->data_type;
            bool cond7 = left && right;
            bool cond8 = cond7 && same_type(left, to);
            bool cond9 = cond8 && same_type(right, from);
            if (cond9)
                return true;
        }
        if (assign_on(fn, to, from))
            return true;
    }
    return false;
}

bool has_assign(Node *to, Node *from) {
    bool cond0 = to == NULL;
    bool cond1 = from == NULL;
    bool cond2 = cond0 || cond1;
    if (cond2)
        return false;
    return assign_on(ura.tree, to, from);
}

bool same_type(Node *left, Node *right) {
    bool cond0 = left == NULL || right == NULL;
    if (cond0)
        return true;
    Token *first = left->token;
    Token *second = right->token;
    bool is_array = first->type == ARRAY && second->type == ARRAY;
    bool is_ref = first->type == REF && second->type == REF;
    bool is_decl = includes(first->type, STRUCT, ENUM, SPEC, NULL);
    bool is_named = is_decl && first->type == second->type;
    bool cond1 = is_array || is_ref;
    if (cond1)
        return same_type(left->data_type, right->data_type);
    if (first->type == FN_TYPE && second->type == FN_TYPE) {
        if (left->children_count != right->children_count)
            return false;
        for (int i = 0; i < left->children_count; i++) {
            if (!same_type(left->children[i], right->children[i]))
                return false;
        }
        return same_type(left->data_type, right->data_type);
    }
    if (is_named) {
        bool same_node = left->declared == right->declared;
        bool same_name = strcmp2(first->name, second->name);
        return same_node && same_name;
    }
    bool is_same = first->type == second->type;
    bool is_bits = first->bits == second->bits;
    bool is_sign = (first->flags & TOKEN_UINT) == (second->flags & TOKEN_UINT);
    return is_same && is_bits && is_sign;
}

//     fn square(n i32) i32:     fn_type_of  ->  fn(i32) i32
Node *fn_type_of(Node *fn) {
    Node *type = new_type(FN_TYPE, 0, false);
    type->token->name = "fn";
    type->token->flags |= TOKEN_TYPE;
    type->data_type = fn->ret_type;
    if (type->data_type == NULL)
        type->data_type = new_type(VOID, 0, false);
    for (int i = 0; i < fn->params_count; i++)
        append(type->children, fn->params[i]->data_type);
    return type;
}

bool same_params(Node *left, Node *right) {
    bool ok = left->params_count == right->params_count;
    for (int i = 0; ; i++) {
        bool cond0 = ok && i < left->params_count;
        if (!cond0) break;
        Node *first = left->params[i]->data_type;
        Node *second = right->params[i]->data_type;
        ok = same_type(first, second);
    }
    return ok;
}

void enter_scope(Node *node) {
    append(ura.scopes, node);
    ura.scope = node;
}

void exit_scope(void) {
    ura.scopes_count--;
    ura.scope = NULL;
    if (ura.scopes_count > 0)
        ura.scope = ura.scopes[ura.scopes_count - 1];
}

bool has_pack(Node *fn) {
    return fn && (fn->token->flags & TOKEN_PACK);
}

bool is_pack_fn(Node *fn) {
    return has_pack(fn) && fn->params_count > 0;
}

//     for n in args     args is the pack param of this fn
bool pack_iter(Node *iter) {
    bool is_arr = iter && iter->value_type && iter->value_type->token->type == ARRAY;
    bool is_param = is_arr && iter->declared && iter->declared->token->type == PARAM;
    if (!is_param)
        return false;
    Node *fn = find_scope(FN_DEC);
    if (!is_pack_fn(fn))
        return false;
    return fn->params[fn->params_count - 1] == iter->declared;
}

//     take(args)     pack T[] fills a list param of the same item type
bool pack_fits_list(Node *arg, Node *type) {
    bool packed = pack_iter(arg);
    if (!packed)
        return false;
    bool is_ref = type && type->token->type == REF;
    if (is_ref)
        return false;
    bool is_arr = type && type->token->type == ARRAY;
    if (is_arr)
        return false;
    Node *item = list_item(type);
    bool has_item = item && arg->value_type && arg->value_type->data_type;
    if (!has_item)
        return false;
    return same_type(arg->value_type->data_type, item);
}

Node *find_scope(Type type) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        if (ura.scopes[i]->token->type == type)
            return ura.scopes[i];
    }
    return NULL;
}

//     fn main() i32:
//         count i32 = 0
//         fn bump():
//             count += 1
//
//     ura.captures     (bump, count)
//     normalize        bump(&count)     bump() -> bump(&count)
//
//     main --&count--> outer --&count--> bump
Node *capture(int at, Node *found) {
    //     width i32 = 80     globals, nothing to pass
    Type home = ura.scopes[at]->token->type;
    bool is_global = home == MODULE || home == STRUCT;
    if (is_global)
        return found;
    for (int i = ura.scopes_count - 1; i > at; i--) {
        Node *fn = ura.scopes[i];
        if (fn->token->type != FN_DEC)
            continue;
        bool is_new = true;
        for (int j = 0; j < ura.captures_count; j++) {
            Node *seen = ura.captures[j];
            is_new = is_new && !(seen->left == fn && seen->declared == found);
        }
        if (!is_new)
            continue;
        Node *saved = new_node(copy_token(NULL, CAPTURE));
        saved->left = fn;
        saved->declared = found;
        append(ura.captures, saved);
    }
    return found;
}

//     outer vars, in find order
int capture_from(Node **list, Node *fn) {
    int count = 0;
    for (int i = 0; i < ura.captures_count; i++) {
        if (ura.captures[i]->left == fn)
            list[count++] = ura.captures[i]->declared;
    }
    return count;
}

//     x i32 = 1
//     if a > 0:
//         io::out($"{x}")       outer x
//         x i32 = 2             inner x starts here
//
//     no outer x     use before declare     assert_name
Node *find_declare(char *name) {
    Node *below = NULL;
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *scope = ura.scopes[i];
        if (scope->token->type == FN_DEC) {
            for (int j = 0; j < scope->params_count; j++) {
                Node *param = scope->params[j];
                if (strcmp2(param->token->name, name))
                    return capture(i, param);
            }
        }
        for (int j = 0; j < scope->children_count; j++) {
            Node *child = scope->children[j];
            if (child->token->type == ASSIGN)
                child = child->left;
            bool is_same = child->token->type == DECLARE;
            //     struct File: pub mode     File's own code says mode
            //     main only sets it         anyone else says File::mode
            bool is_member = (child->token->flags & TOKEN_PUB) && child->token->parent;
            if (is_same && is_member && scope->token->type != STRUCT)
                continue;
            //     struct: pub x     visible by name     x     not
            bool is_static = scope->token->type != STRUCT || (child->token->flags & TOKEN_PUB);
            bool cond0 = is_same && is_static && strcmp2(child->token->name, name);
            bool cond1 = cond0 && child->value_type == NULL;
            if (cond1) {
                if (below == NULL)
                    below = child;
                continue;
            }
            if (cond0)
                return capture(i, child);
        }
    }
    Node *global = find_child(ura.tree, DECLARE, name);
    if (global)
        return global;
    return below;
}

Node *find_child(Node *scope, Type type, char *name) {
    for (int i = 0; i < scope->children_count; i++) {
        Node *child = scope->children[i];
        bool is_same = child->token->type == type;
        bool cond0 = is_same && strcmp2(child->token->name, name);
        if (cond0)
            return child;
    }
    return NULL;
}

//     Array<i32>     data i32[]     item is i32
//     i32[]          item is i32
Node *list_item(Node *type) {
    bool is_ref = type && type->token->type == REF;
    if (is_ref)
        type = type->data_type;
    bool is_arr = type && type->token->type == ARRAY;
    if (is_arr)
        return type->data_type;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_struct)
        return NULL;
    Node *data = find_child(type->declared, DECLARE, "data");
    bool has = data && data->data_type && data->data_type->token->type == ARRAY;
    if (!has)
        return NULL;
    return data->data_type->data_type;
}

//     fn push(value T)         item is T
//     fn push(...args T)       item is T, pack is T[]
Node *push_item(Node *push) {
    bool has = push && push->params_count >= 2 && push->params[1]->data_type;
    if (!has)
        return NULL;
    Node *type = push->params[1]->data_type;
    bool pack = (push->token->flags & TOKEN_PACK);
    if (!pack)
        return type;
    Node *item = list_item(type);
    if (item)
        return item;
    return type;
}

Node *find_parent(Node *owner) {
    Node *parent = NULL;
    if (owner->token->parent)
        parent = find_named(STRUCT, owner->token->parent);
    return parent;
}

bool is_parent(Node *type, Node *found) {
    bool is_none = type == NULL || found == NULL;
    bool is_struct = !is_none && type->token->type == STRUCT;
    is_struct = is_struct && found->token->type == STRUCT;
    bool cond0 = !is_struct || found->declared == NULL;
    if (cond0)
        return false;
    Node *owner = found->declared;
    while (true) {
        owner = find_parent(owner);
        bool cond1 = owner && owner != type->declared;
        if (!cond1) break;
    }
    return owner != NULL;
}

//     fn feed(a &Animal)
//     feed(&dog)       ok, first parent only
//     feed(dog)        ok when takes_value (operators)
bool fits_child(Node *type, Node *found, bool takes_value) {
    bool is_none = type == NULL || found == NULL;
    bool cond0 = is_none || type->token->type != REF;
    if (cond0)
        return false;
    bool is_ref = found->token->type == REF;
    if (is_ref)
        found = found->data_type;
    bool is_fit = is_ref || takes_value;
    return is_fit && is_parent(type->data_type, found);
}

//     f(5)          literal fits     5 into i64
//     f(a)          same type
//     f(&dog)       &Dog where &Animal
//     f(small)      i8 into i32
//
//     [1, 2]     fits Array<i32> the same way a declare does
bool fits_array_value(Node *value, Node *type) {
    bool is_list = value && value->token->type == ARRAY_VALUE;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_list || !is_struct)
        return false;
    Node *push = find_fn(type->declared, NONE, "push", NULL, 0);
    Node *item = push_item(push);
    bool has_item = item != NULL;
    if (!has_item)
        return false;
    for (int i = 0; i < value->children_count; i++) {
        if (!fits_field(value->children[i], item))
            return false;
    }
    return true;
}

//     {y: 26}     field value fits the struct field
bool fits_field(Node *value, Node *type) {
    bool is_none = value == NULL || type == NULL;
    if (is_none)
        return true;
    bool nested = value->token->type == STRUCT_VALUE && value->value_type == NULL;
    if (nested)
        return fits_struct_value(value, type) || fits_named_value(value, type);
    if (fits_array_value(value, type))
        return true;
    Node *found = value->value_type;
    if (found == NULL)
        return true;
    bool cond0 = fits_literal(value, type) || same_type(found, type);
    bool is_bytes = is_byte_array(found);
    bool is_text = is_bytes && has_assign(type, found);
    bool wide = can_widen(found, type);
    bool cond1 = cond0 || wide;
    bool cond2 = cond1 || is_text;
    return cond2;
}

//     {host: 1}     named struct, every given name is a field
bool fits_named_value(Node *value, Node *type) {
    if (type && type->token->type == REF)
        type = type->data_type;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_struct)
        return false;
    Node *decl = type->declared;
    bool is_unnamed = decl->token->name && strncmp(decl->token->name, "unnamed", 7) == 0;
    if (is_unnamed)
        return false;
    for (int i = 0; i < value->children_count; i++) {
        Node *attr = value->children[i];
        Node *found = find_child(decl, DECLARE, attr->token->name);
        if (found == NULL)
            return false;
        if (attr->left && !fits_field(attr->left, found->data_type))
            return false;
    }
    return true;
}

//     {y: 26, m: 1}     every name is a field of the param struct
bool fits_struct_value(Node *value, Node *type) {
    if (type && type->token->type == REF)
        type = type->data_type;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (!is_struct)
        return false;
    Node *decl = type->declared;
    //     Point     named structs keep the first fitting overload
    bool is_unnamed = decl->token->name && strncmp(decl->token->name, "unnamed", 7) == 0;
    if (!is_unnamed)
        return false;
    for (int i = 0; i < value->children_count; i++) {
        Node *attr = value->children[i];
        Node *found = find_child(decl, DECLARE, attr->token->name);
        if (found == NULL)
            return false;
        if (attr->left && !fits_field(attr->left, found->data_type))
            return false;
    }
    return true;
}

//     a + b         +(&a, &b)
bool fits_types(Node *fn, Node **args, int count, bool is_op, bool text) {
    int expected = fn->params_count;
    int fixed = expected;
    if (has_pack(fn) && fixed > 0)
        fixed -= 1;
    bool cond0 = (fn->token->flags & TOKEN_VARG) && count >= expected;
    bool is_pack = has_pack(fn) && count >= fixed;
    bool ok = is_op || cond0 || is_pack || expected == count;
    int last = fixed;
    if (is_pack)
        last = count;
    Node *pack = NULL;
    if (is_pack && fn->params_count > 0)
        pack = list_item(fn->params[fn->params_count - 1]->data_type);
    for (int j = 0; ; j++) {
        bool cond1 = ok && j < last && j < count;
        if (!cond1) break;
        Node *found = args[j]->value_type;
        Node *type = NULL;
        bool in_params = j < fn->params_count;
        if (in_params)
            type = fn->params[j]->data_type;
        bool extra = is_pack && j >= fixed;
        if (extra)
            type = pack;
        bool missing = extra && type == NULL;
        if (missing) {
            ok = false;
            break;
        }
        //     take(x Any)     any value packs
        bool want_any = is_any(type);
        if (want_any)
            continue;
        //     {year: 26}     no type yet     match the param fields
        bool is_value = args[j]->token->type == STRUCT_VALUE && found == NULL;
        if (is_value) {
            //     {year: 26}     unnamed param     {value: 1, next: 2}     named Node
            bool unnamed_fit = fits_struct_value(args[j], type);
            bool named_fit = fits_named_value(args[j], type);
            ok = unnamed_fit || named_fit;
            continue;
        }
        bool is_ref = type && type->token->type == REF;
        bool takes_ref = is_op && is_ref && found && found->token->type != REF;
        bool is_child = fits_child(type, found, is_op);
        if (takes_ref)
            type = type->data_type;
        bool cond2 = fits_literal(args[j], type) || same_type(found, type);
        //     take([1, 2])     Array param     not operator =
        cond2 = cond2 || (!is_op && fits_array_value(args[j], type));
        //     T = &Node     name of that ref reads as Node, still fits &Node
        bool is_name = args[j]->token->type == ID && args[j]->declared;
        bool same_ref = is_ref && is_name && has_ref_type(args[j]);
        same_ref = same_ref && same_type(args[j]->declared->value_type, type);
        //     first()     returns &Node, also reads as Node
        bool is_call = returns_ref(args[j]);
        bool call_ref = is_ref && is_call && same_type(args[j]->declared->ret_type, type);
        same_ref = same_ref || call_ref;
        //     "hi"     i8[]     String param via operator =
        //     ages["ada"]     operator, only when no i8[] overload fits
        bool is_bytes = is_byte_array(found);
        bool is_assign = is_bytes && has_assign(type, found);
        bool is_text = text && is_assign;
        bool cond3 = cond2 || same_ref;
        bool cond4 = cond3 || is_child;
        bool cond5 = cond4 || can_widen(found, type);
        bool cond6 = cond5 || is_text;
        bool pack_list = !is_op && pack_fits_list(args[j], type);
        ok = cond6 || pack_list;
    }
    return ok;
}

//     +     operator+        in     operator.in
//     []    operator[]       clean  operator.clean
//     inner scope first, then out
char *op_name(Type type) {
    char *word = NULL;
    if (type == BAND)
        word = "&";
    if (type == LBRACK)
        word = "[]";
    if (type == CLEAN)
        word = "clean";
    for (int i = 0; word == NULL && specials[i].value; i++) {
        if (specials[i].token.type == type)
            word = specials[i].value;
    }
    for (int i = 0; word == NULL && keywords[i].value; i++) {
        if (keywords[i].token.type == type)
            word = keywords[i].value;
    }
    if (word == NULL)
        return NULL;
    char *dot = "";
    if (type == IN || type == CLEAN)
        dot = ".";
    return fmt("operator%s%s", dot, word);
}

//     find_fn(NULL, 0, "add", args, 2)       add(1, 2)
//     find_fn(NULL, ADD, NULL, args, 2)      a + b  ->  "operator+"
//     find_fn(point, 0, "make", ...)         one struct / mod
//
//     overloads     first whose params fit
//     named, none fit     first with that name     error can show it
//     operator in         3 params
Node *find_fn(Node *scope, Type symbol, char *name, Node **args, int count) {
    bool is_op = name == NULL;
    if (is_op)
        name = op_name(symbol);
    int size = count;
    if (symbol == IN)
        size = 3;
    int top = ura.scopes_count - 1;
    if (scope)
        top = -1;
    Node *named = NULL;
    for (int i = top; i >= -1; i--) {
        Node *at = ura.tree;
        if (i >= 0)
            at = ura.scopes[i];
        if (scope)
            at = scope;
        for (int j = 0; j < at->children_count; j++) {
            Node *fn = at->children[j];
            Type kind = fn->token->type;
            bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
            bool has_name = is_fn && fn->token->name && name;
            bool same = has_name && strcmp2(fn->token->name, name);
            bool is_body = kind == FN_DEC;
            bool right_size = is_body && fn->params_count == size;
            bool cond4 = same && (!is_op || right_size);
            if (!cond4)
                continue;
            if (named == NULL)
                named = fn;
            bool is_in = symbol == IN;
            bool is_ref1 = is_in && fn->params[1]->data_type->token->type == REF;
            bool is_ref2 = is_in && fn->params[2]->data_type->token->type == REF;
            bool has_refs = !is_in || (is_ref1 && is_ref2);
            bool cond5 = has_refs && fits_types(fn, args, count, is_op, !is_op);
            if (cond5)
                return fn;
        }
    }
    //     ages["ada"]     i8[] fits a String key when no exact overload exists
    if (is_op) {
        for (int i = top; i >= -1; i--) {
            Node *at = ura.tree;
            if (i >= 0)
                at = ura.scopes[i];
            if (scope)
                at = scope;
            for (int j = 0; j < at->children_count; j++) {
                Node *fn = at->children[j];
                Type kind = fn->token->type;
                bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
                bool has_name = is_fn && fn->token->name && name;
                bool same = has_name && strcmp2(fn->token->name, name);
                bool is_body = kind == FN_DEC;
                bool right_size = is_body && fn->params_count == size;
                bool cond4 = same && right_size;
                if (!cond4)
                    continue;
                bool is_in = symbol == IN;
                bool is_ref1 = is_in && fn->params[1]->data_type->token->type == REF;
                bool is_ref2 = is_in && fn->params[2]->data_type->token->type == REF;
                bool has_refs = !is_in || (is_ref1 && is_ref2);
                bool cond5 = has_refs && fits_types(fn, args, count, is_op, true);
                if (cond5)
                    return fn;
            }
        }
        return NULL;
    }
    return named;
}

//     date({year: 26})     how many overloads fit this call
int count_fits(Node *scope, Type symbol, char *name, Node **args, int count) {
    bool is_op = name == NULL;
    if (is_op)
        name = op_name(symbol);
    int size = count;
    if (symbol == IN)
        size = 3;
    if (scope == NULL)
        scope = ura.tree;
    int fits = 0;
    for (int j = 0; j < scope->children_count; j++) {
        Node *fn = scope->children[j];
        Type kind = fn->token->type;
        bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
        bool has_name = is_fn && fn->token->name && name;
        bool same = has_name && strcmp2(fn->token->name, name);
        bool is_body = kind == FN_DEC;
        bool right_size = is_body && fn->params_count == size;
        bool cond4 = same && (!is_op || right_size);
        if (!cond4)
            continue;
        bool is_in = symbol == IN;
        bool is_ref1 = is_in && fn->params[1]->data_type->token->type == REF;
        bool is_ref2 = is_in && fn->params[2]->data_type->token->type == REF;
        bool has_refs = !is_in || (is_ref1 && is_ref2);
        bool cond5 = has_refs && fits_types(fn, args, count, is_op, !is_op);
        if (cond5)
            fits++;
    }
    return fits;
}

Node *find_owner(Node *call) {
    Token *token = call->token;
    for (int i = ura.scopes_count - 1; ; i--) {
        bool cond0 = i >= 0 && !(token->flags & TOKEN_METHOD);
        if (!cond0) break;
        Node *scope = ura.scopes[i];
        bool is_local = scope->token->type != STRUCT;
        Node **args = call->children;
        int count = call->children_count;
        bool cond1 = is_local && find_fn(scope, NONE, token->name, args, count);
        if (cond1)
            return scope;
    }
    if (!(token->flags & TOKEN_METHOD))
        return ura.tree;
    if (!assert_receiver(call))
        return NULL;
    Node *type = call->children[0]->value_type;
    if (type && type->token->type == REF)
        type = type->data_type;
    if (type == NULL)
        return NULL;
    return type->declared;
}

Node *find_named(Type type, char *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *found = find_child(ura.scopes[i], type, name);
        if (found)
            return found;
    }
    return find_child(ura.tree, type, name);
}

//     /tmp/app/@/orm/_.ura     orm
//     ~/.ura/deps/orm@0.0.1/_.ura     orm
char *pkg_of_path(char *path) {
    if (path == NULL)
        return NULL;
    char *at = strstr(path, "/@/");
    if (at) {
        char *name = at + 3;
        return fmt("%.*s", (int)strcspn(name, "/"), name);
    }
    char *deps = strstr(path, "/.ura/deps/");
    if (deps) {
        char *name = deps + strlen("/.ura/deps/");
        return fmt("%.*s", (int)strcspn(name, "/@"), name);
    }
    return NULL;
}

bool file_uses(ucgFile *file, char *pkg) {
    bool none = file == NULL || pkg == NULL;
    if (none)
        return false;
    for (int i = 0; i < ura.use_files_count; i++) {
        bool same_file = ura.use_files[i] == file;
        bool same_pkg = ura.use_pkgs[i] && strcmp2(ura.use_pkgs[i], pkg);
        if (same_file && same_pkg)
            return true;
    }
    return false;
}

//     type Table = Orm::Table     Orm::Table
char *alias_target(Node *alias) {
    Node *type = alias ? alias->data_type : NULL;
    if (type == NULL)
        return "T";
    char *text = "";
    for (int i = 0; i < type->children_count; i++) {
        if (type->children[i]->token->name)
            text = fmt("%s%s::", text, type->children[i]->token->name);
    }
    if (type->token->name)
        text = fmt("%s%s", text, type->token->name);
    if (text[0] == 0)
        return "T";
    return text;
}

bool alias_visible(Node *alias, ucgFile *file) {
    bool none = alias == NULL || alias->token->file == NULL || file == NULL;
    if (none)
        return false;
    if (alias->token->file == file)
        return true;
    char *pkg = pkg_of_path(alias->token->file->path);
    char *here = pkg_of_path(file->path);
    bool same_pkg = pkg && here && strcmp2(pkg, here);
    if (same_pkg)
        return true;
    if (file_uses(file, pkg))
        return true;
    char *path = alias->token->file->path;
    for (int i = 0; i < ura.use_files_count; i++) {
        bool same_file = ura.use_files[i] == file && ura.use_paths[i] && path;
        if (!same_file)
            continue;
        if (strcmp2(ura.use_paths[i], path))
            return true;
        char *dir = dirname2(ura.use_paths[i]);
        bool under = dir && strncmp2(path, dir, strlen(dir));
        if (under)
            return true;
    }
    return false;
}

//     Table     local type Table wins
//     two packages     clash when the name is used
Node *find_alias(Token *at, char *name) {
    for (int i = ura.scopes_count - 1; i >= 0; i--) {
        Node *found = find_child(ura.scopes[i], TYPE_ALIAS, name);
        if (found)
            return found;
    }
    if (ura.tree == NULL || at == NULL)
        return find_named(TYPE_ALIAS, name);
    Node *local = NULL;
    int locals = 0;
    Node *seen = NULL;
    Node *other = NULL;
    int visibles = 0;
    for (int i = 0; i < ura.tree->children_count; i++) {
        Node *child = ura.tree->children[i];
        bool is_alias = child->token->type == TYPE_ALIAS && child->token->name;
        bool same = is_alias && strcmp2(child->token->name, name);
        if (!same)
            continue;
        bool mine = child->token->file && at->file && child->token->file == at->file;
        if (mine) {
            locals++;
            local = child;
            continue;
        }
        if (!alias_visible(child, at->file))
            continue;
        visibles++;
        if (seen == NULL)
            seen = child;
        else if (other == NULL)
            other = child;
    }
    bool pick = locals == 1;
    if (pick)
        return local;
    bool clash = locals > 1 || (locals == 0 && visibles > 1);
    if (clash) {
        char *left = "one";
        char *right = "another";
        Node *first = local ? local : seen;
        Node *second = locals > 1 ? local : other;
        if (locals > 1) {
            first = NULL;
            for (int i = 0; i < ura.tree->children_count; i++) {
                Node *child = ura.tree->children[i];
                bool is_alias = child->token->type == TYPE_ALIAS && child->token->name;
                bool same = is_alias && strcmp2(child->token->name, name);
                bool mine = same && child->token->file && at->file && child->token->file == at->file;
                if (!mine)
                    continue;
                if (first == NULL)
                    first = child;
                else {
                    second = child;
                    break;
                }
            }
        }
        char *pkg1 = first && first->token->file ? pkg_of_path(first->token->file->path) : NULL;
        char *pkg2 = second && second->token->file ? pkg_of_path(second->token->file->path) : NULL;
        if (pkg1)
            left = pkg1;
        else if (first)
            left = alias_target(first);
        if (pkg2)
            right = pkg2;
        else if (second)
            right = alias_target(second);
        char *msg = fmt("'%s' comes from both %s and %s", name, left, right);
        char *fix = fmt("pick one, like: type %s = %s", name, alias_target(first));
        assert_error(at, msg, fix);
        return first;
    }
    if (locals == 0 && visibles == 1)
        return seen;
    return NULL;
}

Node *find_module(Node *path) {
    Token *at = path->token;
    Node *module = NULL;
    if (at->type == ID)
        module = find_named(MODULE, at->name);
    if (at->type == DOUBLE_DOTS) {
        Node *outer = find_module(path->left);
        if (outer == NULL)
            return NULL;
        at = path->right->token;
        module = find_child(outer, MODULE, at->name);
    }
    assert_found(at, module, "unknown module or type", fmt("mod %s:", at->name));
    return module;
}

void analyze_type(Node *type) {
    if (type == NULL)
        return;
    Token *token = type->token;
    if (includes(token->type, ARRAY, REF, NULL))
        analyze_type(type->data_type);
    if (token->type == FN_TYPE) {
        for (int i = 0; i < type->children_count; i++)
            analyze_type(type->children[i]);
        analyze_type(type->data_type);
        return;
    }
    if (token->type != STRUCT)
        return;
    //     {x: 1, y: 2}     unnamed struct, declared already set
    bool is_unnamed = type->declared && token->name && strncmp(token->name, "unnamed", 7) == 0;
    if (is_unnamed)
        return;
    //     type Opt = Maybe<i32>     Opt is the target
    bool is_bare = type->children_count == 0 && token->name;
    Node *alias = NULL;
    if (is_bare)
        alias = find_alias(token, token->name);
    if (alias && alias->data_type) {
        analyze_type(alias->data_type);
        type[0] = alias->data_type[0];
        return;
    }
    type->declared = find_named(STRUCT, token->name);
    //     Flag     not a struct, maybe enum or spec
    Node *named = NULL;
    bool cond0 = type->declared == NULL && type->children_count == 0;
    if (cond0)
        named = find_named(ENUM, token->name);
    //     Status          core spec
    //     Http::Status    nested enum
    bool nested_enum = named && find_child(ura.tree, ENUM, token->name) == NULL;
    nested_enum = nested_enum && find_child(ura.tree, SPEC, token->name);
    if (nested_enum)
        named = NULL;
    bool cond1 = cond0 && named == NULL;
    if (cond1)
        named = find_named(SPEC, token->name);
    if (named) {
        token->type = named->token->type;
        if (token->type == ENUM)
            token->bits = 32;
        type->declared = named;
        return;
    }
    if (type->children_count) {
        Node *module = find_named(MODULE, type->children[0]->token->name);
        for (int i = 1; ; i++) {
            bool cond1 = module && i < type->children_count;
            if (!cond1) break;
            module = find_child(module, MODULE, type->children[i]->token->name);
        }
        type->declared = NULL;
        Node *named = NULL;
        if (module) {
            named = find_child(module, STRUCT, token->name);
            if (named == NULL)
                named = find_child(module, ENUM, token->name);
            if (named == NULL)
                named = find_child(module, SPEC, token->name);
            if (named == NULL)
                named = find_child(module, TYPE_ALIAS, token->name);
        }
        if (named && named->token->type == TYPE_ALIAS && named->data_type) {
            analyze_type(named->data_type);
            type[0] = named->data_type[0];
            return;
        }
        if (named) {
            token->type = named->token->type;
            if (token->type == ENUM)
                token->bits = 32;
            type->declared = named;
            return;
        }
    }
    //     a Maybe = Maybe<i32>::some(5)     leave open, ASSIGN fills
    bool is_open = type->declared == NULL && token->name;
    is_open = is_open && strchr(token->name, '<') == NULL;
    is_open = is_open && find_template(token->name);
    if (is_open)
        return;
    char *fix = fmt("struct %s:", token->name);
    assert_found(token, type->declared, "unknown type", fix);
}

void analyze_fn(Node *fn) {
    for (int i = 0; i < fn->params_count; i++)
        analyze_type(fn->params[i]->data_type);
    analyze_type(fn->ret_type);
}

void analyze_scope(Node *node) {
    int count = 0;
    enter_scope(node);
    for (int i = 0; i < node->children_count; i++) {
        Node *child = node->children[i];
        // clang-format off
        switch (child->token->type) {
        case DECLARE: {
            //     pub mode i32 = 1     one global, not a field
            if (!(child->token->flags & TOKEN_PUB))
                child->token->index = count++;
            ura_analyze(child);
            break;
        }
        case STRUCT: case MODULE: case ENUM: analyze_scope(child); break;
        case SPEC: ura_analyze(child); break;
        case FN_DEC: case PROTO: analyze_fn(child); break;
        default: break;
        }
        // clang-format on
    }
    exit_scope();
}

bool fits_literal(Node *value, Node *type) {
    Node *found = value->value_type;
    Type kind = value->token->type;
    bool is_number = includes(kind, INT, FLOAT, NULL);
    bool is_literal = is_number && !(value->token->flags & TOKEN_TYPE);
    bool cond0 = !is_literal || !found || !type;
    if (cond0)
        return false;
    bool cond1 = found->token->type != kind || type->token->type != kind;
    if (cond1)
        return false;
    bool is_float = kind == FLOAT;
    bool is_same_bit = (value->token->bits == 1) == (type->token->bits == 1);
    return is_float || is_same_bit;
}

//     $"..." as i8[]     freed at end of line, not returned
bool is_byte_array(Node *type) {
    if (type == NULL || type->token->type != ARRAY)
        return false;
    Node *item = type->data_type;
    return item && item->token->type == INT && item->token->bits == 8;
}

//     a Maybe = ...     Maybe has no <i32> yet
bool is_open_template(Node *type) {
    while (type && includes(type->token->type, REF, ARRAY, NULL))
        type = type->data_type;
    if (type == NULL || type->token->name == NULL)
        return false;
    if (type->declared || strchr(type->token->name, '<'))
        return false;
    return find_template(type->token->name) != NULL;
}

//     a Maybe = Maybe<i32>::some(5)     declare becomes Maybe<i32>
bool fill_template_decl(Node *decl, Node *got) {
    Node *leaf = decl->data_type;
    while (leaf && includes(leaf->token->type, REF, ARRAY, NULL))
        leaf = leaf->data_type;
    Node *have = got;
    if (have && have->token->type == REF)
        have = have->data_type;
    char *prefix = fmt("%s<", leaf->token->name);
    int n = strlen(prefix);
    bool ok = have && have->token->name && strncmp2(have->token->name, prefix, n);
    ok = ok && have->declared;
    if (!ok) {
        char *msg = fmt("expected %s<...>", leaf->token->name);
        if (got && got->token->name)
            msg = fmt("expected %s<...>, found '%T'", leaf->token->name, got);
        assert_error(decl->token, msg, fmt("write it: %s %s<T> = ...", decl->token->name,
            leaf->token->name));
        return false;
    }
    leaf->token->name = have->token->name;
    leaf->token->type = have->token->type;
    if (have->token->type == ENUM)
        leaf->token->bits = 32;
    leaf->declared = have->declared;
    decl->value_type = decl->data_type;
    return true;
}

//     a Maybe<i32> = Maybe::some(5)     rewrite Maybe to Maybe<i32>
void inject_instance(Node *expr, Node *want) {
    if (expr == NULL || want == NULL)
        return;
    if (want->token->type == REF)
        want = want->data_type;
    if (want == NULL || want->token->name == NULL)
        return;
    if (strchr(want->token->name, '<') == NULL)
        return;
    Node *at = expr;
    while (at->token->type == DOUBLE_DOTS && at->left &&
           at->left->token->type == DOUBLE_DOTS)
        at = at->left;
    bool cond0 = at->token->type == DOUBLE_DOTS && at->left;
    if (!cond0)
        return;
    Node *id = at->left;
    if (id->token->type != ID || id->token->name == NULL)
        return;
    if (strchr(id->token->name, '<'))
        return;
    if (find_template(id->token->name) == NULL)
        return;
    char *prefix = fmt("%s<", id->token->name);
    int n = strlen(prefix);
    if (!strncmp2(want->token->name, prefix, n))
        return;
    id->token->name = want->token->name;
}

//     Map::new()     needs Map<K, V> from the place
bool is_open_instance(Node *expr) {
    if (expr == NULL || expr->token->type != DOUBLE_DOTS)
        return false;
    Node *id = expr->left;
    while (id && id->token->type == DOUBLE_DOTS)
        id = id->left;
    bool named = id && id->token->type == ID && id->token->name;
    if (!named)
        return false;
    if (strchr(id->token->name, '<'))
        return false;
    return find_template(id->token->name) != NULL;
}

void fill_place(Node *value, Node *want) {
    if (value == NULL)
        return;
    bool open = is_open_instance(value);
    inject_instance(value, want);
    if (open)
        ura_analyze(value);
}

bool slot_owner(Node *fn, Node *type) {
    bool has = fn && fn->params_count >= 3 && fn->params[0]->data_type;
    if (!has)
        return false;
    Node *owner = fn->params[0]->data_type;
    if (owner->token->type == REF)
        owner = owner->data_type;
    return same_type(owner, type);
}

Node *slot_index(Node *index, Node *want) {
    bool is_enum = index->value_type && index->value_type->token->type == ENUM;
    bool want_int = want && want->token->type == INT && want->token->bits == 32;
    want_int = want_int && !(want->token->flags & TOKEN_UINT);
    if (is_enum && want_int)
        return new_cast(index, want);
    set_literal_type(index, want);
    index = widen(index, want);
    return analyze_copy(index, want, false);
}

Node *find_slot_set(Node *type, Node **index, Node **value) {
    for (int i = ura.scopes_count - 1; i >= -1; i--) {
        Node *at = ura.tree;
        if (i >= 0)
            at = ura.scopes[i];
        for (int j = 0; j < at->children_count; j++) {
            Node *fn = at->children[j];
            bool named = fn->token->type == FN_DEC && fn->token->name;
            named = named && strcmp2(fn->token->name, "operator[]=");
            if (!named || !slot_owner(fn, type))
                continue;
            Node *want_index = fn->params[1]->data_type;
            Node *want_value = fn->params[2]->data_type;
            if (want_index->token->type == REF)
                want_index = want_index->data_type;
            if (want_value->token->type == REF)
                want_value = want_value->data_type;
            Node *try_index = slot_index(*index, want_index);
            Node *try_value = *value;
            set_literal_type(try_value, want_value);
            try_value = widen(try_value, want_value);
            try_value = analyze_copy(try_value, want_value, false);
            bool index_ok = try_index->value_type && same_type(try_index->value_type, want_index);
            bool value_ok = try_value->value_type && same_type(try_value->value_type, want_value);
            if (index_ok && value_ok) {
                *index = try_index;
                *value = try_value;
                return fn;
            }
        }
    }
    return NULL;
}

void set_literal_type(Node *literal, Node *type) {
    //     p Point = if ok: {x: 1} else: {x: 2}
    //     if a: if b: {x: 1} else: {x: 2} else: {x: 3}
    //     inner if after ':'     is_value still false
    bool is_if = literal->token->type == IF;
    if (is_if) {
        literal->token->flags |= TOKEN_VALUE;
        for (Node *branch = literal; branch; branch = branch->next) {
            Node *value = branch_value(branch);
            if (value)
                set_literal_type(value, type);
        }
        literal->value_type = type;
        return;
    }
    bool is_match = literal->token->type == MATCH;
    if (is_match) {
        literal->token->flags |= TOKEN_VALUE;
        for (int i = 0; i < literal->children_count; i++) {
            Node *value = branch_value(literal->children[i]);
            bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
            gone = gone || leaves(value);
            if (value && !gone)
                set_literal_type(value, type);
        }
        literal->value_type = type;
        return;
    }
    bool is_array = literal->token->type == ARRAY_VALUE;
    //     [ [1] = 10 ]     operator []=     Array / Map
    //     before raw T[] fill     else [1] = 10 is a value
    bool is_slot = is_array && literal->children_count > 0;
    bool any_slot = false;
    bool all_slot = is_slot;
    for (int i = 0; is_slot && i < literal->children_count; i++) {
        Node *child = literal->children[i];
        bool one = child->token->type == ASSIGN && child->left;
        one = one && child->left->token->type == ARRAY_VALUE;
        one = one && child->left->children_count == 1;
        if (one)
            any_slot = true;
        else
            all_slot = false;
    }
    bool want_struct = takes_operator(type) && type->declared;
    if (any_slot && !all_slot) {
        assert_error(literal->token, "indexed and plain items can't mix in one literal", "[ [1] = 10 ]");
        return;
    }
    if (all_slot && want_struct) {
        bool ok = true;
        Node *chosen = NULL;
        for (int i = 0; i < literal->children_count; i++) {
            Node *child = literal->children[i];
            Node *fn = find_slot_set(type, &child->left->children[0], &child->right);
            if (fn == NULL) {
                char *msg = fmt("'%T' has no operator '[]=' for this index and value", type);
                assert_error(child->token, msg, "operator []= (list &T, index i32, value V):");
                ok = false;
                break;
            }
            chosen = fn;
        }
        if (ok && chosen) {
            literal->declared = chosen;
            literal->value_type = type;
        }
        return;
    }
    if (all_slot) {
        assert_error(literal->token, "indexed items need a type with operator '[]='", "[ [1] = 10 ]");
        return;
    }
    bool cond0 = is_array && type && type->token->type == ARRAY;
    if (cond0) {
        for (int i = 0; i < literal->children_count; i++) {
            fill_place(literal->children[i], type->data_type);
            set_literal_type(literal->children[i], type->data_type);
        }
        literal->value_type = type;
        return;
    }
    //     nums Array<i32> = [10, 20, 30]
    //     [10, 20, 30]     i32[], no length
    //     push(T)          fill one by one     clean frees that buffer
    bool is_struct = is_array && type && type->token->type == STRUCT;
    bool has_decl = is_struct && type->declared;
    Node *push = NULL;
    if (has_decl)
        push = find_fn(type->declared, NONE, "push", NULL, 0);
    Node *item = push_item(push);
    bool has_item = item != NULL;
    bool takes_value = item && item->token->type != REF;
    bool fits = takes_value;
    for (int i = 0; fits && i < literal->children_count; i++) {
        Node *child = literal->children[i];
        fill_place(child, item);
        set_literal_type(child, item);
        child = widen(child, item);
        //     ["NONE"]     i8[]     push wants String     same as a call arg
        child = analyze_copy(child, item, false);
        literal->children[i] = child;
        bool has_type = child->value_type != NULL;
        fits = has_type && same_type(child->value_type, item);
    }
    if (fits) {
        literal->declared = push;
        literal->value_type = type;
        return;
    }
    //     p Point = {x: 1}     x takes Point.x's type
    //     n i32 = {x: 1}       data_type keeps i32 for the error
    bool is_value = literal->token->type == STRUCT_VALUE;
    if (is_value)
        literal->data_type = type;
    bool cond1 = is_value && type && type->token->type == STRUCT;
    bool cond2 = cond1 && type->declared;
    if (cond2) {
        Node *decl = type->declared;
        for (int i = 0; i < literal->children_count; i++) {
            Node *attr = literal->children[i];
            Token *name = attr->token;
            Node *found = find_child(decl, DECLARE, name->name);
            if (!assert_attr(decl, name, found))
                continue;
            Node *want = found->data_type;
            attr->declared = found;
            name->index = found->token->index;
            if (attr->left == NULL) {
                char *msg = fmt("'{%s}' unpacks only on the left of '='", name->name);
                assert_error(name, msg, "write it like: {name, age} = value");
                continue;
            }
            fill_place(attr->left, want);
            attr->left = analyze_copy(attr->left, want, false);
            set_literal_type(attr->left, want);
            attr->left = widen(attr->left, want);
        }
        literal->value_type = type;
    }
    //     t f32 = 0.8 - 0.28     literals take f32 too
    bool is_math = includes(literal->token->type, ADD, SUB, MUL, DIV, MOD, NEG, NULL);
    bool cond3 = is_math && type && literal->left;
    if (cond3) {
        set_literal_type(literal->left, type);
        if (literal->right)
            set_literal_type(literal->right, type);
        bool is_left = same_type(literal->left->value_type, type);
        bool is_right = !literal->right || same_type(literal->right->value_type, type);
        bool cond4 = is_left && is_right && literal->left->value_type;
        if (cond4)
            literal->value_type = type;
    }
    if (fits_literal(literal, type))
        literal->value_type = type;
}

Node *type_of_decl(Node *decl) {
    Node *type = new_node(copy_token(decl->token, STRUCT));
    type->token->flags |= TOKEN_TYPE;
    type->declared = decl;
    return type;
}

//     {Image: "x", n: 1}     no place type     name the fields from the values
void infer_struct_value(Node *literal) {
    if (literal == NULL || literal->token->type != STRUCT_VALUE)
        return;
    if (literal->value_type)
        return;
    Node *decl = new_node(copy_token(literal->token, STRUCT));
    for (int i = 0; i < literal->children_count; i++) {
        Node *attr = literal->children[i];
        Node *value = attr->left;
        if (value == NULL)
            return;
        if (value->token->type == STRUCT_VALUE)
            infer_struct_value(value);
        if (value->value_type == NULL)
            return;
        Token *name = copy_token(attr->token, DECLARE);
        Node *field = new_node(name);
        field->data_type = value->value_type;
        append(decl->children, field);
    }
    Node *found = intern_unnamed(decl);
    analyze_scope(found);
    Node *type = type_of_decl(found);
    set_literal_type(literal, type);
}

bool can_widen(Node *from, Node *to) {
    bool is_int = from->token->type == INT && to->token->type == INT;
    bool is_bool = from->token->bits == 1;
    bool is_wider = !is_bool && to->token->bits > from->token->bits;
    bool is_safe = (from->token->flags & TOKEN_UINT) == (to->token->flags & TOKEN_UINT) || (from->token->flags & TOKEN_UINT);
    return is_int && is_wider && is_safe;
}

Node *new_cast(Node *value, Node *type) {
    Node *cast = new_node(copy_token(value->token, CAST));
    cast->left = value;
    cast->value_type = type;
    return cast;
}

Node *cast_vararg(Node *value) {
    Node *type = value->value_type;
    if (type == NULL)
        return value;
    bool is_small_int = type->token->type == INT && type->token->bits < 32;
    bool is_small_float = type->token->type == FLOAT && type->token->bits < 64;
    if (is_small_int)
        return new_cast(value, new_type(INT, 32, false));
    if (type->token->type == INT && type->token->bits > 32 && type->token->bits < 64)
        return new_cast(value, new_type(INT, 64, (type->token->flags & TOKEN_UINT) != 0));
    bool lacks_f80 = !X86_MACHINE || WINDOWS_MACHINE;
    if (lacks_f80 && type->token->type == FLOAT && type->token->bits > 64)
        return new_cast(value, new_type(FLOAT, 64, false));
    if (is_small_float)
        return new_cast(value, new_type(FLOAT, 64, false));
    return value;
}

Node *widen(Node *value, Node *type) {
    bool cond0 = value->value_type == NULL || type == NULL;
    bool cond1 = cond0 || !can_widen(value->value_type, type);
    if (cond1)
        return value;
    return new_cast(value, type);
}

//     Vec + Vec     Pair == Pair     both look up a user operator
bool takes_operator(Node *type) {
    return type && includes(type->token->type, STRUCT, SPEC, NULL);
}

bool analyze_operands(Node *node) {
    ura_analyze(node->left);
    ura_analyze(node->right);
    if (!assert_value(node->right, node->token))
        return false;
    Node *type = node->left->value_type;
    if (takes_operator(type)) {
        analyze_operator(node);
        return false;
    }
    //     1 + 9000000000     both literals, wider type wins
    Node *ltype = node->left->value_type;
    Node *rtype = node->right->value_type;
    bool is_pair = fits_literal(node->left, rtype) && fits_literal(node->right, ltype);
    bool cond1 = is_pair && ltype->token->bits < rtype->token->bits;
    if (cond1)
        set_literal_type(node->left, rtype);
    set_literal_type(node->right, node->left->value_type);
    set_literal_type(node->left, node->right->value_type);
    node->left = widen(node->left, node->right->value_type);
    node->right = widen(node->right, node->left->value_type);
    return true;
}

//     fn f(p Point, n i64, a &Animal)
//     f(q, 5, &dog)    ->    f(copy of q, 5 as i64, &dog as &Animal)
Node *new_any(Node *value) {
    Node *node = new_node(copy_token(value->token, ANY));
    node->left = value;
    node->value_type = any_type();
    return node;
}

void pack_args(Node *node, int fixed) {
    Node *list = new_node(copy_token(node->token, ARRAY_VALUE));
    Node *want = node->declared->params[node->declared->params_count - 1]->data_type;
    Node *item = list_item(want);
    bool any_pack = is_any(item);
    for (int i = fixed; i < node->children_count; i++) {
        Node *extra = node->children[i];
        if (any_pack)
            extra = new_any(extra);
        append(list->children, extra);
    }
    set_literal_type(list, want);
    node->children_count = fixed;
    append(node->children, list);
}

//     print(n i8)     n goes through cast_vararg
void convert_args(Node *node) {
    Node *fn = node->declared;
    int fixed = fn->params_count;
    if (has_pack(fn) && fixed > 0)
        fixed -= 1;
    for (int i = 0; i < node->children_count; i++) {
        Node *arg = node->children[i];
        bool is_extra = i >= fn->params_count;
        bool is_c = (fn->token->flags & TOKEN_VARG) && is_extra;
        if (is_c) {
            node->children[i] = cast_vararg(arg);
            continue;
        }
        if (i >= fixed)
            break;
        Node *type = fn->params[i]->data_type;
        bool want_any = is_any(type);
        if (want_any) {
            infer_struct_value(arg);
            if (!is_any(arg->value_type))
                arg = new_any(arg);
            node->children[i] = arg;
            continue;
        }
        if (pack_fits_list(arg, type)) {
            Node *set = list_set(type);
            if (set == NULL) {
                char *msg = fmt("'%T' has no operator '[]=' to take this pack", type);
                assert_error(arg->token, msg, "operator []= (list &T, index i32, value V):");
                break;
            }
            Node *cast = new_cast(arg, type);
            cast->right = type;
            FLAG_PUT(cast->token->flags, TOKEN_PACK, true);
            node->children[i] = cast;
            continue;
        }
        arg = analyze_copy(arg, type, false);
        //     T = &Node     name of that ref keeps the ref
        bool want_ref = type && type->token->type == REF;
        bool is_name = arg->token->type == ID && arg->declared;
        bool cond0 = want_ref && is_name && has_ref_type(arg);
        bool same_ref = cond0 && same_type(arg->declared->value_type, type);
        if (same_ref)
            arg->value_type = arg->declared->value_type;
        bool is_call = want_ref && returns_ref(arg);
        bool call_ref = is_call && same_type(arg->declared->ret_type, type);
        if (call_ref)
            arg->value_type = arg->declared->ret_type;
        set_literal_type(arg, type);
        arg = widen(arg, type);
        if (fits_child(type, arg->value_type, false))
            arg = new_cast(arg, type);
        node->children[i] = arg;
    }
    if (has_pack(fn))
        pack_args(node, fixed);
}

//     b Point = make()     move
//     b Point = a          copy, operator =
//     return a             move
//
//     clean, no operator =     can't copy     double free
Node *analyze_copy(Node *value, Node *type, bool is_return) {
    //     [1, 2]     set_literal_type fills Array     the list is a temp
    bool is_list = value && value->token->type == ARRAY_VALUE;
    if (is_list)
        return value;
    Node *from = value->value_type;
    bool is_named = type && includes(type->token->type, STRUCT, SPEC, NULL);
    bool is_struct = is_named && from;
    if (!is_struct)
        return value;
    if (is_any(type) && same_type(type, from)) {
        bool is_local = value->token->type == ID && !has_ref_type(value);
        bool is_variable = includes(value->token->type, ID, DOT, ACCESS, NULL);
        is_variable = is_variable || returns_ref(value);
        bool is_move = !is_variable || (is_return && is_local);
        if (is_move)
            return value;
        Node *copy = new_node(copy_token(value->token, COPY));
        copy->value_type = type;
        append(copy->children, value);
        return copy;
    }
    bool is_same = same_type(type, from);
    bool is_local = value->token->type == ID && !has_ref_type(value);
    bool is_variable = includes(value->token->type, ID, DOT, ACCESS, NULL);
    //     a.first()     item still lives in a, copy like a[0]
    is_variable = is_variable || returns_ref(value);
    bool is_move = is_same && (!is_variable || (is_return && is_local));
    if (is_move)
        return value;
    Node *dest = new_node(copy_token(value->token, ID));
    dest->value_type = type;
    Node *args[] = { dest, value };
    Node *fn = find_fn(NULL, ASSIGN, NULL, args, 2);
    if (fn == NULL) {
        bool cond0 = is_same && needs_clean(type);
        if (cond0)
            assert_copy(value, type);
        return value;
    }
    Node *other = value;
    if (fn->params[1]->data_type->token->type == REF)
        other = new_addr(value);
    Node *copy = new_node(copy_token(value->token, COPY));
    copy->declared = fn;
    copy->value_type = type;
    append(copy->children, other);
    return copy;
}

Node *new_addr(Node *arg) {
    Node *addr = new_node(copy_token(arg->token, ADDR));
    addr->left = arg;
    addr->value_type = new_type(REF, 0, false);
    addr->value_type->data_type = arg->value_type;
    return addr;
}

//     operator + (a &Vec, b &Vec) Vec:
//     c = a + b      ->      c = +(&a, &b)
void analyze_operator(Node *node) {
    Node *args[] = { node->left, node->right };
    if (node->right->value_type == NULL)
        return;
    Node *fn = find_fn(NULL, node->token->type, NULL, args, 2);
    if (!assert_operator(node, fn))
        return;
    node->token->type = FN_CALL;
    node->token->name = fn->token->name;
    node->right = NULL;
    node->declared = fn;
    for (int i = 0; i < 2; i++) {
        Node *arg = args[i];
        Node *type = fn->params[i]->data_type;
        bool is_ref = type->token->type == REF;
        bool takes_ref = is_ref && arg->value_type->token->type != REF;
        if (takes_ref)
            arg = new_addr(arg);
        append(node->children, arg);
    }
    convert_args(node);
    node->value_type = fn->ret_type;
}

Node *branch_value(Node *branch) {
    int last = branch->children_count - 1;
    while (true) {
        bool cond0 = last >= 0 && branch->children[last]->token->type == CLEAN;
        bool cond1 = cond0 && branch->children[last]->declared;
        if (!cond1) break;
        last--;
    }
    if (last < 0)
        return NULL;
    return branch->children[last];
}

bool leaves(Node *node) {
    bool is_call = node && node->token->type == FN_CALL && node->declared;
    if (!is_call)
        return false;
    Node *fn = node->declared;
    bool is_fn = fn->token->type == FN_DEC;
    if (!is_fn)
        return false;
    return leaves(branch_value(fn));
}

char *format_of(Node *type) {
    Token *token = type->token;
    if (token->type == ENUM)
        return "%d";
    if (token->type == ARRAY) {
        Token *item = type->data_type->token;
        bool is_text = item->type == INT && item->bits == 8;
        if (is_text)
            return "%s";
        return NULL;
    }
    if (token->type == FLOAT) {
        if (token->bits <= 64)
            return "%f";
        if (X86_MACHINE && !WINDOWS_MACHINE && token->bits == 80)
            return "%Lf";
        return NULL;
    }
    bool cond0 = token->type != INT || token->bits > 64;
    if (cond0)
        return NULL;
    if (token->bits == 1)
        return "%s";
    if ((token->flags & TOKEN_CHAR))
        return "%c";
    //     print('é')     $"..." builds the letter, arg is text
    if (token->bits == 21)
        return "%s";
    if (token->bits > 32)
        return (token->flags & TOKEN_UINT) ? "%llu" : "%lld";
    return (token->flags & TOKEN_UINT) ? "%u" : "%d";
}

Node *new_call(Token *token, Node *fn) {
    Node *call = new_node(copy_token(token, FN_CALL));
    call->token->name = fn->token->name;
    call->declared = fn;
    call->value_type = fn->ret_type;
    return call;
}

Node *analyze_operator_text(Token *token, Node *first) {
    Node *value = first;
    while (true) {
        bool is_enum = value->value_type && value->value_type->token->type == ENUM;
        bool cond0 = value->value_type && (format_of(value->value_type) == NULL || is_enum);
        if (!cond0) break;
        Node *type = value->value_type;
        Node *fn = find_fn(NULL, FORMAT, NULL, &value, 1);
        bool is_again = false;
        for (Node *at = value; at != first; at = at->children[0]->left)
            is_again = is_again || at->declared == fn;
        bool is_ref = fn && fn->params[0]->data_type->token->type == REF;
        bool ok = is_ref && fn->ret_type && !is_again;
        //     Flag.TOKEN_TYPE     no $     print 0
        if (is_enum && !ok)
            break;
        char *msg = fmt("'%T' has no operator '$'", type);
        char *fix = fmt("add it, like: operator $ (value &%T) i8[]:", type);
        if (is_again) {
            msg = fmt("operator $ of '%T' comes back to itself", type);
            fix = "make one of them return something else";
        }
        if (!assert_true(ok, token, msg, fix))
            break;
        Node *call = new_call(token, fn);
        append(call->children, new_addr(value));
        value = call;
    }
    return value;
}

Node *new_text(Token *token, char *text) {
    Node *node = new_node(copy_token(token, STRING_VALUE));
    node->token->string = text;
    ura_analyze(node);
    return node;
}

//     $"{line}"    ->    Line{a: Point{x: 1, y: 2}, b: Point{x: 3, y: 4}}
//
//     struct inside itself     {..}
//     array, no format         [..]
//     & attribute              &Point
void analyze_format_value(Node *node, Node *value) {
    Node *type = value->value_type;
    bool is_struct = type && type->token->type == STRUCT;
    bool is_plain = is_struct && find_fn(NULL, FORMAT, NULL, &value, 1) == NULL;
    if (!is_plain) {
        append(node->children, analyze_operator_text(node->token, value));
        return;
    }
    Node *decl = type->declared;
    bool is_again = false;
    for (Node *at = value; at->token->type == DOT; at = at->left)
        is_again = is_again || at->left->value_type->declared == decl;
    if (is_again) {
        append(node->children, new_text(node->token, "{..}"));
        return;
    }

    append(node->children, new_text(node->token, fmt("%s{", decl->token->name)));
    char *comma = "";
    for (int i = 0; i < decl->children_count; i++) {
        Node *attr = decl->children[i];
        if (attr->token->type != DECLARE || (attr->token->flags & TOKEN_PUB))
            continue;
        char *label = fmt("%s%s: ", comma, attr->token->name);
        append(node->children, new_text(node->token, label));
        comma = ", ";

        Node *dot = new_node(copy_token(node->token, DOT));
        dot->token->index = attr->token->index;
        dot->left = value;
        dot->right = new_node(attr->token);
        dot->value_type = attr->data_type;
        Type kind = attr->data_type->token->type;
        bool is_list = kind == ARRAY && format_of(attr->data_type) == NULL;
        bool is_hidden = is_list && find_fn(NULL, FORMAT, NULL, &dot, 1) == NULL;
        if (kind == REF) {
            char *name = fmt("%T", attr->data_type);
            append(node->children, new_text(node->token, name));
        } else if (is_hidden) {
            append(node->children, new_text(node->token, "[..]"));
        } else {
            analyze_format_value(node, dot);
        }
    }
    append(node->children, new_text(node->token, "}"));
}

void analyze_format(Node *node) {
    Node **values = node->children;
    int count = node->children_count;
    zero_init(node->children);
    for (int i = 0; i < count; i++) {
        ura_analyze(values[i]);
        analyze_format_value(node, values[i]);
    }

    char *format = "";
    for (int i = 0; i < node->children_count; i++) {
        Node *value = node->children[i];
        char *conv = NULL;
        if (value->value_type)
            conv = format_of(value->value_type);
        if (conv == NULL)
            return;
        format = fmt("%s%s", format, conv);
        //     'é'     unic stays i21, letter from the code point
        bool is_letter = value->value_type->token->bits == 21;
        if (value->value_type->token->bits != 1 && !is_letter)
            node->children[i] = cast_vararg(value);
    }
    Node *only = node->children_count == 1 ? node->children[0] : NULL;
    bool cond0 = only && only->value_type->token->type == ARRAY;
    if (cond0) {
        node[0] = only[0];
        return;
    }
    node->token->string = format;
    node->value_type = new_type(ARRAY, 0, false);
    node->value_type->data_type = new_type(INT, 8, false);
}

//     DOUBLE_DOTS                 SPEC_VALUE circle   declared: CASE circle
//     ├── ID Shape          ->    └── ATTR 0          declared: PARAM radius
//     └── FN_CALL circle              └── FLOAT 2.0
void analyze_spec_value(Node *node, Node *spec) {
    Node *member = node->right;
    for (int i = 0; i < member->children_count; i++)
        ura_analyze(member->children[i]);
    member->declared = find_child(spec, CASE, member->token->name);
    if (!assert_case(member, spec, false))
        return;
    convert_args(member);
    Node *found = member->declared;
    for (int i = 0; i < member->children_count; i++) {
        Node *value = member->children[i];
        Node *attr = new_node(copy_token(value->token, ATTR));
        attr->token->index = i;
        attr->left = value;
        attr->declared = found->params[i];
        member->children[i] = attr;
    }
    member->token->type = SPEC_VALUE;
    member->value_type = new_type(SPEC, 0, false);
    member->value_type->token->name = spec->token->name;
    member->value_type->declared = spec;
    node[0] = member[0];
}

//     CASE                         CASE
//     └── FN_CALL rect       ->    ├── DECLARE w &f32
//         ├── ID w                 ├── DECLARE h &f32
//         └── ID h                 └── ...the body
void analyze_match_spec(Node *branch, Node *spec) {
    int at = 0;
    for (int i = 0; i < branch->params_count; i++) {
        Node *value = branch->params[i];
        value->declared = find_child(spec, CASE, value->token->name);
        if (!assert_case(value, spec, true))
            continue;
        Node *found = value->declared;
        //     case a(x), b(y):     one stored     names must match that case
        bool is_alone = branch->params_count == 1 || value->children_count == 0;
        char *split = fmt("give it its own branch: case %s(...):", value->token->name);
        char *many = "a case with names must be alone in its branch";
        if (!assert_true(is_alone, value->token, many, split))
            continue;
        for (int j = 0; j < value->children_count; j++) {
            if (value->children[j]->token->type == DECLARE) {
                at++;
                continue;
            }
            Token *name = value->children[j]->token;
            char *fix = fmt("like: case %s(x):", value->token->name);
            bool ok = name->type == ID;
            if (!assert_true(ok, name, "expected a name for the value", fix))
                continue;
            Node *decl = new_node(copy_token(name, DECLARE));
            decl->data_type = new_type(REF, 0, false);
            decl->data_type->data_type = found->params[j]->data_type;
            decl->value_type = decl->data_type;
            value->children[j] = decl;
            //     fn f():
            //         x i32 = 1
            //         t = hold make()     hold sits after x
            append(branch->children, decl);
            for (int k = branch->children_count - 1; k > at; k--)
                branch->children[k] = branch->children[k - 1];
            branch->children[at++] = decl;
        }
    }
}

void analyze_call(Node *node, Node *scope) {
    //     a.next.show()     show(&a.next)     next is already &T
    //     env::get() ? x     the match re-reads a call that already resolved
    if (node->declared && node->value_type)
        return;
    bool is_method = (node->token->flags & TOKEN_METHOD) && node->children_count > 0;
    int start = 0;
    if (is_method) {
        start = 1;
        Node *recv = node->children[0];
        bool is_addr = recv->token->type == ADDR && recv->left;
        if (is_addr)
            ura_analyze(recv->left);
        //     a.next.show()     ->  show(&a.next)     next is already &T
        bool cond_ref = is_addr && recv->left->value_type;
        cond_ref = cond_ref && recv->left->value_type->token->type == REF;
        if (cond_ref)
            node->children[0] = recv->left;
        //     Flag::TOKEN_TYPE.has(bits)     enum methods take the value
        bool is_enum = is_addr && !cond_ref && recv->left->value_type;
        is_enum = is_enum && recv->left->value_type->token->type == ENUM;
        if (is_enum)
            node->children[0] = recv->left;
        //     p.move(1)     left already analyzed, finish &p
        bool keep_addr = is_addr && !cond_ref && !is_enum;
        if (keep_addr && assert_address(recv)) {
            Node *held = recv->left->value_type;
            bool is_ref = held && held->token->type == REF;
            if (is_ref)
                recv->value_type = held;
            if (!is_ref) {
                Node *ref = new_type(REF, 0, false);
                ref->data_type = held;
                recv->value_type = ref;
            }
        }
        if (!is_addr)
            ura_analyze(recv);
    }
    Node *owner = scope;
    if (owner == NULL)
        owner = find_owner(node);
    char *name = node->token->name;
    Node **args = node->children;
    Node *fn = NULL;
    //     app.get("/x", req Req) Res: body     analyze the handler first
    for (int i = start; i < node->children_count; i++) {
        Node *arg = node->children[i];
        if (arg->token->type != FN_DEC)
            continue;
        analyze_fn(arg);
        ura_analyze(arg);
        arg->value_type = fn_type_of(arg);
    }
    //     date({year: 26})     type the field values before overload pick
    for (int i = start; i < node->children_count; i++) {
        if (node->children[i]->token->type == STRUCT_VALUE)
            ura_analyze(node->children[i]);
    }
    //     f fn(i32) i32 = square
    //     f(1)     use the variable, not a fn named f
    Node *fn_var = NULL;
    if (!is_method) {
        Node *var = find_declare(name);
        Node *vt = var ? var->value_type : NULL;
        if (vt && vt->token->type == REF)
            vt = vt->data_type;
        if (var && vt && vt->token->type == FN_TYPE)
            fn_var = var;
    }
    if (fn_var) {
        Node *vt = fn_var->value_type;
        if (vt->token->type == REF)
            vt = vt->data_type;
        Node *sig = new_node(copy_token(fn_var->token, FN_DEC));
        sig->ret_type = vt->data_type;
        for (int i = 0; i < vt->children_count; i++) {
            Node *param = new_node(copy_token(fn_var->token, PARAM));
            param->token->name = fmt("arg%d", i);
            param->data_type = vt->children[i];
            param->value_type = param->data_type;
            append(sig->params, param);
        }
        node->left = fn_var;
        node->declared = sig;
        fn = sig;
    }
    if (owner && !fn)
        fn = find_fn(owner, NONE, name, args, node->children_count);
    //     take(Maybe::some(5))     fill Maybe from the param first
    for (int i = start; fn && i < node->children_count; i++) {
        if (node->children[i]->token->type == FN_DEC)
            continue;
        bool is_slot = i < fn->params_count;
        bool pack_extra = is_pack_fn(fn) && i >= fn->params_count - 1;
        if (pack_extra) {
            Node *item = list_item(fn->params[fn->params_count - 1]->data_type);
            inject_instance(node->children[i], item);
        }
        if (is_slot && !pack_extra)
            inject_instance(node->children[i], fn->params[i]->data_type);
        ura_analyze(node->children[i]);
    }
    for (int i = start; !fn && i < node->children_count; i++) {
        if (node->children[i]->token->type == FN_DEC)
            continue;
        ura_analyze(node->children[i]);
    }
    if (owner && !fn_var)
        node->declared = find_fn(owner, NONE, name, args, node->children_count);
    //     date({y: 1})     two overloads both have y
    bool has_value = false;
    for (int i = start; i < node->children_count; i++) {
        if (node->children[i]->token->type == STRUCT_VALUE)
            has_value = true;
    }
    bool many = has_value && owner && !fn_var;
    many = many && count_fits(owner, NONE, name, args, node->children_count) > 1;
    if (many)
        assert_error(node->token, fmt("'%s' is ambiguous", name),
            "use fields that fit only one form");
    //     nope()     undeclared     still report
    bool ok = owner && assert_call(node, scope);
    if (ok)
        convert_args(node);
    if (ok)
        node->value_type = node->declared->ret_type;
    //     a.last()     &i32, used as i32     like list[i]
    //     Array<&Node>.last()     stays &Node
    bool cond0 = ok && node->value_type;
    bool is_ref = cond0 && returns_ref(node);
    if (is_ref)
        node->value_type = node->value_type->data_type;
    if (ok && is_method && node->children_count > 0) {
        Node *recv = node->children[0]->value_type;
        if (recv && recv->token->type == REF)
            recv = recv->data_type;
        bool has_decl = recv && recv->declared;
        Node *push = NULL;
        if (has_decl)
            push = find_fn(recv->declared, NONE, "push", NULL, 0);
        Node *item = push_item(push);
        bool has_item = item != NULL;
        bool keep = item && item->token->type == REF;
        if (keep)
            node->value_type = item;
    }
}

bool is_unpack(Node *node) {
    if (node == NULL || node->token->type != STRUCT_VALUE)
        return false;
    if (node->children_count == 0)
        return false;
    for (int i = 0; i < node->children_count; i++) {
        if (node->children[i]->left)
            return false;
    }
    return true;
}

//     {name, age} = foo()
//     got0 unnamed = foo()
//     name = got0.name
//     age = got0.age
void analyze_unpack(Node *node) {
    Node *pat = node->left;
    ura_analyze(node->right);
    Node *from = node->right->value_type;
    bool is_ref = from && from->token->type == REF;
    if (is_ref)
        from = from->data_type;
    bool is_struct = from && from->token->type == STRUCT && from->declared;
    if (!is_struct) {
        char *msg = "unpack wants a struct";
        if (from)
            msg = fmt("can't unpack '%T'", from);
        assert_error(pat->token, msg, "use {name, age} = value");
        return;
    }
    Node *decl = from->declared;
    Token *tok = copy_token(pat->token, DECLARE);
    tok->name = fmt("got%d", pat->token->line);
    Node *got = new_node(tok);
    got->data_type = from;
    got->value_type = from;
    node->left = got;
    node->token->flags |= TOKEN_UNPACK;
    int insert_at = -1;
    if (ura.scope) {
        for (int j = 0; j < ura.scope->children_count; j++) {
            if (ura.scope->children[j] == node)
                insert_at = j;
        }
    }
    for (int i = 0; i < pat->children_count; i++) {
        Node *attr = pat->children[i];
        Token *name = attr->token;
        Node *field = find_child(decl, DECLARE, name->name);
        if (!assert_attr(decl, name, field))
            continue;
        Node *found = find_declare(name->name);
        Node *dest = NULL;
        bool known = found && found->value_type;
        if (known) {
            dest = new_node(copy_token(name, ID));
            dest->declared = found;
            dest->value_type = found->value_type;
            if (found->value_type->token->type == REF)
                dest->value_type = found->value_type->data_type;
            assert_type(dest, field->data_type);
        } else if (found) {
            Node *id = new_node(copy_token(name, ID));
            id->declared = found;
            assert_name(id);
            continue;
        } else {
            dest = new_node(copy_token(name, DECLARE));
            dest->data_type = field->data_type;
            dest->value_type = field->data_type;
            if (ura.scope) {
                append(ura.scope->children, dest);
                bool can_insert = insert_at >= 0;
                if (can_insert) {
                    insert_at++;
                    Node *last = ura.scope->children[ura.scope->children_count - 1];
                    int tail = ura.scope->children_count - 1 - insert_at;
                    Node **from = ura.scope->children + insert_at;
                    memmove(from + 1, from, tail * sizeof(Node *));
                    ura.scope->children[insert_at] = last;
                }
            }
        }
        Node *base = new_node(copy_token(got->token, ID));
        base->token->name = got->token->name;
        base->declared = got;
        base->value_type = from;
        Node *dot = new_node(copy_token(name, DOT));
        dot->left = base;
        dot->right = new_node(copy_token(name, ID));
        dot->token->index = field->token->index;
        dot->value_type = field->data_type;
        Token *asg_tok = copy_token(node->token, ASSIGN);
        asg_tok->flags &= ~TOKEN_UNPACK;
        Node *asg = new_node(asg_tok);
        asg->left = dest;
        asg->right = analyze_copy(dot, field->data_type, false);
        append(node->children, asg);
    }
    node->right = analyze_copy(node->right, from, false);
    set_literal_type(node->right, from);
    node->value_type = from;
}

//     x i32 = 1 + y        ASSIGN       value_type i32
//                          /    \
//                    DECLARE x   ADD    value_type i32
//                               /   \
//                          INT 1     ID y   declared -> the DECLARE of y
//
//     Color::red      ->  INT 0
//     math::add(1)    ->  add(1)
//     list[i]         ->  [](&list, i)
//     a + b           ->  +(&a, &b)
Node *spec_decl(Node *type) {
    if (type == NULL || type->token->type != SPEC || type->declared == NULL)
        return NULL;
    if (type->declared->token->type != SPEC)
        return NULL;
    return type->declared;
}

Node *spec_case_at(Node *spec, int want) {
    int seen = 0;
    for (int i = 0; spec && i < spec->children_count; i++) {
        Node *one = spec->children[i];
        if (one->token->type != CASE)
            continue;
        if (seen == want)
            return one;
        seen++;
    }
    return NULL;
}

int spec_case_count(Node *spec) {
    int count = 0;
    for (int i = 0; spec && i < spec->children_count; i++) {
        if (spec->children[i]->token->type == CASE)
            count++;
    }
    return count;
}

Node *coalesce_id(Token *from, char *name) {
    Token *token = copy_token(from, ID);
    token->name = name;
    return new_node(token);
}

Node *coalesce_case(Token *from, Node *one, bool named) {
    Node *branch = new_node(copy_token(from, CASE));
    Node *pattern = new_node(copy_token(from, FN_CALL));
    pattern->token->name = one->token->name;
    if (named) {
        for (int i = 0; i < one->params_count; i++)
            append(pattern->children, coalesce_id(from, fmt("__coalesce%d", i)));
    }
    append(branch->params, pattern);
    return branch;
}

Node *coalesce_keep(Token *from, char *spec_name, Node *one) {
    Node *call = new_node(copy_token(from, FN_CALL));
    call->token->name = one->token->name;
    for (int i = 0; i < one->params_count; i++)
        append(call->children, coalesce_id(from, fmt("__coalesce%d", i)));
    Node *path = new_node(copy_token(from, DOUBLE_DOTS));
    path->left = coalesce_id(from, spec_name);
    path->right = call;
    return path;
}

//     got ? fallback
//     the first case is the miss, and a later case keeps its value
//     got ? other
//     the same spec on the right keeps the spec
void analyze_coalesce(Node *node) {
    if (node->left == NULL || node->right == NULL) {
        if (node->left)
            ura_analyze(node->left);
        if (node->right)
            ura_analyze(node->right);
        if (node->left == NULL || !assert_value(node->left, node->token))
            return;
        if (node->right == NULL)
            assert_error(node->token, "expected a value after '?'", NULL);
        return;
    }
    ura_analyze(node->left);
    ura_analyze(node->right);
    if (!assert_value(node->left, node->token) || !assert_value(node->right, node->token))
        return;
    Node *left_type = node->left->value_type;
    Node *right_type = node->right->value_type;
    if (left_type == NULL)
        return;
    Node *spec = spec_decl(left_type);
    Node *miss = spec_case_at(spec, 0);
    if (spec == NULL || miss == NULL) {
        char *msg = fmt("'?' needs a spec on the left, found '%T'", left_type);
        assert_error(node->token, msg, "write it like: got ? fallback");
        return;
    }
    //     got ? {}     the literal has no type until the payload is known
    if (right_type == NULL) {
        int cases = spec_case_count(spec);
        Node *payload = NULL;
        bool same = cases >= 2;
        for (int i = 1; same && i < cases; i++) {
            Node *one = spec_case_at(spec, i);
            if (one == NULL || one->params_count != 1 || one->params[0]->data_type == NULL)
                same = false;
            else if (payload == NULL)
                payload = one->params[0]->data_type;
            else if (!same_type(payload, one->params[0]->data_type))
                same = false;
        }
        if (same && payload) {
            set_literal_type(node->right, payload);
            right_type = node->right->value_type;
        }
    }
    if (right_type == NULL)
        return;
    bool keep = right_type->token->type == SPEC && same_type(left_type, right_type);
    Node *payload = NULL;
    if (!keep) {
        int cases = spec_case_count(spec);
        if (cases < 2) {
            assert_error(node->token, "'?' needs a later case that holds one value", "keep the same spec on the right, or add a case with one value");
            return;
        }
        for (int i = 1; i < cases; i++) {
            Node *one = spec_case_at(spec, i);
            if (one == NULL || one->params_count != 1 || one->params[0]->data_type == NULL) {
                assert_error(node->token, "'?' needs each later case to hold one value", "keep the same spec on the right");
                return;
            }
            if (payload == NULL)
                payload = one->params[0]->data_type;
            else if (!same_type(payload, one->params[0]->data_type)) {
                assert_error(node->token, "'?' needs each later case to hold the same type", "keep the same spec on the right");
                return;
            }
        }
        set_literal_type(node->right, payload);
        node->right = widen(node->right, payload);
        node->right = analyze_copy(node->right, payload, false);
        right_type = node->right->value_type;
        bool fits = right_type && same_type(payload, right_type);
        if (!fits && right_type && right_type->token->type == REF)
            fits = same_type(payload, right_type->data_type);
        if (!fits) {
            char *msg = fmt("can't apply '?' to '%T' and '%T'", left_type, right_type);
            assert_error(node->token, msg, "the fallback must be the later case value, or the same spec");
            return;
        }
    }

    Node *left = node->left;
    Node *right = node->right;
    Token *at = node->token;
    char *spec_name = left_type->token->name;
    node->token = copy_token(at, MATCH);
    node->token->flags |= TOKEN_VALUE;
    node->left = left;
    node->right = NULL;

    Node *missed = coalesce_case(at, miss, false);
    append(missed->children, right);
    append(node->children, missed);
    int cases = spec_case_count(spec);
    for (int i = 1; i < cases; i++) {
        Node *one = spec_case_at(spec, i);
        Node *hit = coalesce_case(at, one, true);
        if (keep) {
            append(hit->children, coalesce_keep(at, spec_name, one));
        } else {
            append(hit->children, coalesce_id(at, "__coalesce0"));
        }
        append(node->children, hit);
    }
    ura_analyze(node);
}

void ura_analyze(Node *node) {
    // clang-format off
    switch (node->token->type) {
    case SCOPE: {
        //     fn main(): add(1, 2)
        //     fn add(a i32, b i32) i32:     header first, call works
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type == DECLARE)
                ura_analyze(child);
            //     type Opt = Maybe<i32>
            //     struct Box: x Opt     alias first
            if (includes(child->token->type, SPEC, TYPE_ALIAS, NULL))
                ura_analyze(child);
            if (includes(child->token->type, STRUCT, MODULE, ENUM, NULL))
                analyze_scope(child);
            if (includes(child->token->type, FN_DEC, PROTO, NULL))
                analyze_fn(child);
        }
        for (int i = 0; i < node->children_count; i++) {
            Type kind = node->children[i]->token->type;
            if (!includes(kind, DECLARE, SPEC, TYPE_ALIAS, NULL))
                ura_analyze(node->children[i]);
        }
        break;
    }
    case STRUCT: case MODULE: case ENUM: {
        analyze_scope(node);
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (includes(child->token->type, FN_DEC, STRUCT, MODULE, SPEC, ENUM, TYPE_ALIAS, NULL))
                ura_analyze(child);
        }
        exit_scope();
        break;
    }
    case FN_DEC: case PROTO: {
        enter_scope(node);
        for (int i = 0; i < node->params_count; i++)
            node->params[i]->value_type = node->params[i]->data_type;
        //     fn outer():
        //         bump()
        //         fn bump():     header first
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (includes(child->token->type, FN_DEC, PROTO, NULL))
                analyze_fn(child);
        }
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        exit_scope();
        break;
    }
    case FN_CALL: analyze_call(node, NULL); break;
    case ALLOCATOR: {
        ura_analyze(node->left);
        if (!assert_allocator(node->left))
            break;
        Node *type = node->left->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        ura.alloc_type = type;
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        exit_scope();
        break;
    }
    case RUN: {
        //     @run pool:     local void fn job();  call job
        ura_analyze(node->left);
        if (!assert_pool(node->left))
            break;
        Node *type = node->left->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        ura.thread_type = type;
        Token *tok = copy_token(node->token, FN_DEC);
        tok->name = "job";
        Node *job = new_node(tok);
        for (int i = 0; i < node->children_count; i++)
            append(job->children, node->children[i]);
        zero_init(node->children);
        append(node->children, job);
        enter_scope(node);
        analyze_fn(job);
        ura_analyze(job);
        exit_scope();
        break;
    }
    case LINK: {
        Token *token = node->token;
        if (token->name == NULL)
            break;
        token->string = ucg_find_lib(token->name, token->file);
        if (token->string == NULL) {
            char *msg = fmt("library '%s' not found", token->name);
            char *fix = "install it, or put it in the package's native/ folder";
            assert_error(token, msg, fix);
        }
        break;
    }
    case RETURN: {
        Node *fn = find_scope(FN_DEC);
        if (node->left) {
            inject_instance(node->left, fn->ret_type);
            ura_analyze(node->left);
            //     return $"..."     as i8[]     temp dies on return
            bool is_fmt = node->left->token->type == FORMAT;
            bool ret_bytes = is_byte_array(fn->ret_type);
            if (is_fmt && ret_bytes) {
                char *msg = "returning $\"...\" as i8[] frees the text";
                assert_error(node->left->token, msg, "return a String instead");
            }
            node->left = analyze_copy(node->left, fn->ret_type, true);
            //     fn f() &Node:     return keeps the ref
            Node *ret = fn->ret_type;
            bool ret_ref = ret && ret->token->type == REF;
            bool is_name = node->left->token->type == ID && node->left->declared;
            bool cond14 = ret_ref && is_name && has_ref_type(node->left);
            bool same_ref = cond14 && same_type(node->left->declared->value_type, ret);
            if (same_ref)
                node->left->value_type = node->left->declared->value_type;
            bool is_call = ret_ref && returns_ref(node->left);
            bool call_ref = is_call && same_type(node->left->declared->ret_type, ret);
            if (call_ref)
                node->left->value_type = node->left->declared->ret_type;
            set_literal_type(node->left, fn->ret_type);
            node->left = widen(node->left, fn->ret_type);
        }
        break;
    }
    case DECLARE: {
        analyze_type(node->data_type);
        node->value_type = node->data_type;
        break;
    }
    case ID: {
        //     x &i32                    x reads as i32
        //     f fn(i32) i32 = square    bare f is a fn value
        node->declared = find_declare(node->token->name);
        if (node->declared == NULL) {
            Node *found = find_named(FN_DEC, node->token->name);
            if (found == NULL)
                found = find_named(PROTO, node->token->name);
            if (found) {
                node->declared = found;
                node->value_type = fn_type_of(found);
                break;
            }
        }
        if (!assert_name(node))
            break;
        Node *type = node->declared->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        node->value_type = type;
        break;
    }
    case DOT: {
        //     b.at.x     b may be &T, read through the ref
        //     args.size     pack T[] carries the extra count
        ura_analyze(node->left);
        bool pack_size = pack_iter(node->left) && node->right && node->right->token->name;
        pack_size = pack_size && strcmp2(node->right->token->name, "size");
        if (pack_size) {
            FLAG_PUT(node->token->flags, TOKEN_PACK, true);
            node->value_type = new_type(INT, 32, false);
            break;
        }
        bool cond0 = !assert_struct(node) || !assert_member(node);
        if (cond0)
            break;
        Node *type = node->left->value_type;
        if (type->token->type == REF)
            type = type->data_type;
        Node *decl = type->declared;
        Node *attr = find_child(decl, DECLARE, node->right->token->name);
        if (!assert_attr(decl, node->right->token, attr))
            break;
        node->token->index = attr->token->index;
        node->value_type = attr->data_type;
        break;
    }
    case DOUBLE_DOTS: {
        //     Color::red           enum variant  ->  its number
        //     Point::new()         pub fn
        //     math::add()          mod fn
        //     col::Color::RED      Color is an enum in mod col
        //     g::Point::new()      Point is a struct in mod g
        Token *left = node->left->token;
        bool is_path = left->type == DOUBLE_DOTS;
        Node *module = NULL;
        if (is_path)
            module = find_module(node->left->left);
        Token *step = NULL;
        if (is_path && node->left->right)
            step = node->left->right->token;
        Node *inside = NULL;
        if (module && step)
            inside = find_child(module, ENUM, step->name);
        bool missed = module && step && inside == NULL;
        if (missed)
            inside = find_child(module, SPEC, step->name);
        missed = module && step && inside == NULL;
        if (missed)
            inside = find_child(module, STRUCT, step->name);
        Node *en = NULL;
        if (left->type == ID)
            en = find_named(ENUM, left->name);
        bool is_enum = inside && inside->token->type == ENUM;
        if (en == NULL && is_enum)
            en = inside;
        //     spec Status: ok()     Status::ok()
        bool is_call = node->right->token->type == FN_CALL;
        Node *same_spec = NULL;
        if (left->type == ID)
            same_spec = find_named(SPEC, left->name);
        bool spec_call = is_call && same_spec;
        if (en && !spec_call) {
            Token *name = node->right->token;
            Node *variant = find_child(en, ID, name->name);
            if (variant) {
                Token *value = copy_token(name, INT);
                value->name = NULL;
                value->flags &= ~TOKEN_TYPE;
                value->bits = 32;
                value->num = fmt("%d", variant->token->index);
                Node *type = new_type(ENUM, 32, false);
                type->token->name = en->token->name;
                type->declared = en;
                Node *literal = new_node(value);
                literal->value_type = type;
                node[0] = literal[0];
                break;
            }
            if (same_spec == NULL) {
                char *kind = fmt("enum '%s' has no variant", en->token->name);
                char *fix = fmt("enum %s: %s", en->token->name, name->name);
                assert_found(name, variant, kind, fix);
                break;
            }
        }
        Node *spec = NULL;
        if (left->type == ID)
            spec = find_named(SPEC, left->name);
        bool is_spec = inside && inside->token->type == SPEC;
        if (spec == NULL && is_spec)
            spec = inside;
        //     type Opt = Maybe<i32>     Opt::none()
        if (spec == NULL && left->type == ID) {
            Node *alias = find_alias(left, left->name);
            if (alias && alias->data_type) {
                analyze_type(alias->data_type);
                Node *target = alias->data_type;
                if (target->token->type == SPEC && target->declared)
                    spec = target->declared;
            }
        }
        if (spec) {
            analyze_spec_value(node, spec);
            break;
        }
        Node *member = node->right;
        Node *owner = NULL;
        if (left->type == ID)
            owner = find_named(STRUCT, left->name);
        bool is_struct = inside && inside->token->type == STRUCT;
        if (owner == NULL && is_struct)
            owner = inside;
        if (owner == NULL && left->type == ID) {
            Node *alias = find_alias(left, left->name);
            if (alias && alias->data_type) {
                analyze_type(alias->data_type);
                Node *target = alias->data_type;
                if (target->token->type == STRUCT && target->declared)
                    owner = target->declared;
            }
        }
        bool cond1 = owner && member->token->type != FN_CALL;
        if (cond1) {
            Node *attr = NULL;
            if (member->token->name)
                attr = find_child(owner, DECLARE, member->token->name);
            bool is_static = attr && (attr->token->flags & TOKEN_PUB);
            if (is_static) {
                member->declared = attr;
                if (assert_name(member))
                    member->value_type = attr->value_type;
                node[0] = member[0];
                break;
            }
            assert_pub(member->token, owner->token->name);
            break;
        }
        Node *scope = owner;
        bool prefix_missing = is_path && module == NULL;
        if (owner == NULL && !prefix_missing)
            scope = find_module(node->left);
        bool cond2 = scope && member->token->type == FN_CALL;
        if (cond2)
            analyze_call(member, scope);
        bool cond3 = scope && member->token->type == ID;
        if (cond3) {
            member->declared = find_child(scope, DECLARE, member->token->name);
            if (assert_name(member))
                member->value_type = member->declared->value_type;
        }
        if (scope)
            node[0] = member[0];
        break;
    }
    case ACCESS: {
        //     list[i] ? fallback     the match reads the index again
        bool ready = node->right == NULL && node->value_type;
        if (ready)
            break;
        ura_analyze(node->left);
        ura_analyze(node->right);
        Node *type = node->left->value_type;
        Node *index = node->right->value_type;
        bool is_struct = takes_operator(type);
        bool cond4 = !is_struct || index == NULL;
        if (cond4) {
            if (assert_access(node))
                node->value_type = node->left->value_type->data_type;
            break;
        }
        //     list[i]     [](&list, i)     returns &T
        Node *args[] = { node->left, node->right };
        Node *fn = find_fn(NULL, LBRACK, NULL, args, 2);
        bool ok = fn && fn->ret_type && fn->ret_type->token->type == REF;
        ok = ok && fn->params[0]->data_type->token->type == REF;
        char *msg = fmt("'%T' has no operator '[]' that takes '%T'", type, index);
        if (fn)
            msg = fmt("operator [] of '%T' must take &%T and return '&'", type, type);
        char *fix = fmt("write it like: operator [] (list &%T, i i32) &i32:", type);
        if (!assert_true(ok, node->token, msg, fix))
            break;
        Node *call = new_call(node->token, fn);
        append(call->children, new_addr(node->left));
        append(call->children, node->right);
        convert_args(call);
        node->left = call;
        node->right = NULL;
        node->value_type = fn->ret_type->data_type;
        Node *arr = type;
        if (arr && arr->token->type == REF)
            arr = arr->data_type;
        bool has_decl = arr && arr->declared;
        Node *push = NULL;
        if (has_decl)
            push = find_fn(arr->declared, NONE, "push", NULL, 0);
        Node *item = push_item(push);
        bool has_item = item != NULL;
        if (has_item)
            node->value_type = item;
        call->value_type = node->value_type;
        break;
    }
    case ADDR: {
        ura_analyze(node->left);
        if (!assert_address(node))
            break;
        //     slot &Node     &slot stays &Node
        Node *held = node->left->value_type;
        bool is_ref = held && held->token->type == REF;
        if (is_ref)
            node->value_type = held;
        if (!is_ref) {
            Node *ref = new_type(REF, 0, false);
            ref->data_type = held;
            node->value_type = ref;
        }
        break;
    }
    case LINE_NUMBER: case FILE_NAME: case FN_NAME: {
        //     ura::line 12     ura::filename "src/main.ura"     ura::function "main"
        Token *token = node->token;
        Node *fn = find_scope(FN_DEC);
        Type type = STRING_VALUE;
        if (token->type == LINE_NUMBER) {
            token->num = fmt("%d", token->line);
            token->bits = 32;
            type = INT;
        }
        if (token->type == FILE_NAME)
            token->string = relative_path(token->file);
        if (token->type == FN_NAME) {
            token->string = "";
            if (fn)
                token->string = fn->token->name;
        }
        token->type = type;
        ura_analyze(node);
        break;
    }
    case ARGC: {
        //     ura::argc     main's first C argument
        ura.flags |= URA_ARGS;
        node->value_type = new_type(INT, 32, false);
        break;
    }
    case ARGV: {
        //     ura::argv i8[][]     main's second C argument
        ura.flags |= URA_ARGS;
        Node *item = new_type(ARRAY, 0, false);
        item->data_type = new_type(INT, 8, false);
        Node *list = new_type(ARRAY, 0, false);
        list->data_type = item;
        node->value_type = list;
        break;
    }
    case INT: {
        Token *token = node->token;
        node->value_type = new_type(INT, token->bits, (token->flags & TOKEN_UINT));
        FLAG_PUT(node->value_type->token->flags, TOKEN_CHAR, (token->flags & TOKEN_CHAR));
        break;
    }
    case FLOAT: node->value_type = new_type(FLOAT, node->token->bits, false); break;
    case STRING_VALUE: {
        //     "hi"     i8[]
        Node *array = new_type(ARRAY, 0, false);
        array->data_type = new_type(INT, 8, false);
        node->value_type = array;
        break;
    }
    case ARRAY_VALUE: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool slot = child->token->type == ASSIGN && child->left;
            slot = slot && child->left->token->type == ARRAY_VALUE;
            slot = slot && child->left->children_count == 1;
            if (slot) {
                ura_analyze(child->left->children[0]);
                ura_analyze(child->right);
                child->value_type = child->right->value_type;
                continue;
            }
            if (!is_open_instance(child))
                ura_analyze(child);
        }
        Node *array = new_type(ARRAY, 0, false);
        if (node->children_count)
            array->data_type = node->children[0]->value_type;
        node->value_type = array;
        break;
    }
    case SPEC: {
        for (int i = 0; i < node->children_count; i++)
            analyze_fn(node->children[i]);
        break;
    }
    case TYPE_ALIAS: {
        analyze_type(node->data_type);
        break;
    }
    case STRUCT_VALUE: {
        //     {x: 1, y: 2}     type comes from the place
        for (int i = 0; i < node->children_count; i++) {
            Node *value = node->children[i]->left;
            if (value && !is_open_instance(value))
                ura_analyze(value);
        }
        break;
    }
    case ADD: case SUB: case MUL: case DIV: case MOD:
    case BAND: case BOR: case BXOR: case LSHIFT: case RSHIFT: {
        if (analyze_operands(node))
            node->value_type = node->left->value_type;
        break;
    }
    case EQ: case NQ: case GT: case LT: case GE: case LE: {
        if (analyze_operands(node))
            node->value_type = bool_type();
        break;
    }
    case AND: case OR: {
        ura_analyze(node->left);
        ura_analyze(node->right);
        node->value_type = bool_type();
        break;
    }
    case COALESCE: {
        analyze_coalesce(node);
        break;
    }
    case NEG: case BNOT: {
        ura_analyze(node->left);
        if (assert_unary(node))
            node->value_type = node->left->value_type;
        break;
    }
    case NOT: {
        ura_analyze(node->left);
        node->value_type = bool_type();
        break;
    }
    case FORMAT: analyze_format(node); break;
    case CLEAN: {
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        bool ok = node->children_count == 1;
        ok = ok && includes(node->children[0]->token->type, ID, DOT, ACCESS, NULL);
        char *msg = "clean takes a variable, an attribute or an item";
        assert_true(ok, node->token, msg, "write it like: clean(list.data[i])");
        break;
    }
    case ASSERT: {
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        break;
    }
    case CAST: {
        ura_analyze(node->left);
        analyze_type(node->right);
        node->value_type = node->right;
        break;
    }
    case ANY: {
        ura_analyze(node->left);
        node->value_type = any_type();
        break;
    }
    case SIZEOF: case TYPEOF: {
        if (node->left) {
            ura_analyze(node->left);
            node->right = node->left->value_type;
        }
        analyze_type(node->right);
        if (node->token->type == TYPEOF) {
            node->token->type = STRING_VALUE;
            node->token->string = fmt("%T", node->right);
            ura_analyze(node);
            break;
        }
        node->value_type = new_type(INT, 64, true);
        break;
    }
    case ASSIGN: case ADD_ASSIGN: case SUB_ASSIGN:
    case MUL_ASSIGN: case DIV_ASSIGN: case MOD_ASSIGN:
    case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN: {
        bool unpack = node->token->type == ASSIGN && is_unpack(node->left);
        if (unpack) {
            analyze_unpack(node);
            break;
        }
        ura_analyze(node->left);
        bool open = node->left->token->type == DECLARE;
        open = open && is_open_template(node->left->data_type);
        if (open) {
            //     a Maybe = Maybe<i32>::some(5)     RHS first, then fill declare
            ura_analyze(node->right);
            if (!fill_template_decl(node->left, node->right->value_type))
                break;
        } else {
            inject_instance(node->right, node->left->value_type);
            ura_analyze(node->right);
        }
        bool cond5 = !assert_target(node) || !assert_value(node->right, node->token);
        if (cond5)
            break;
        Node *want = node->left->value_type;
        //     s i8[] = $"..."     format buffer dies at end of line
        bool is_fmt = node->right->token->type == FORMAT;
        if (is_fmt && is_byte_array(want)) {
            char *msg = "storing $\"...\" in i8[] frees the text";
            assert_error(node->right->token, msg, "store it in a String");
        }
        //     T = &Node     name of that ref keeps the ref
        bool want_ref = want && want->token->type == REF;
        bool is_name = node->right->token->type == ID && node->right->declared;
        bool cond11 = want_ref && is_name && has_ref_type(node->right);
        Node *held = NULL;
        if (cond11)
            held = node->right->declared->value_type;
        bool same_ref = cond11 && same_type(held, want);
        if (same_ref)
            node->right->value_type = held;
        bool is_call = want_ref && returns_ref(node->right);
        bool call_ref = is_call && same_type(node->right->declared->ret_type, want);
        if (call_ref)
            node->right->value_type = node->right->declared->ret_type;
        //     q &i32 = same(&a)     call reads as i32, q binds to its address
        bool is_ref = want && want->token->type == REF;
        bool already = node->right->value_type != NULL;
        already = already && node->right->value_type->token->type == REF;
        bool cond6 = is_ref && returns_ref(node->right);
        cond6 = cond6 && !already;
        if (cond6)
            node->right = new_addr(node->right);
        bool is_struct = takes_operator(want);
        //     a += b     structs and specs     a = +(&a, &b)
        bool cond7 = is_struct && base_op[node->token->type];
        if (cond7) {
            analyze_operator(node);
            break;
        }
        bool is_id = node->left->token->type == ID && node->left->declared;
        bool left_ref = is_id && has_ref_type(node->left);
        bool right_ref = node->right->token->type == ADDR;
        right_ref = right_ref || (node->right->value_type && node->right->value_type->token->type == REF);
        right_ref = right_ref || returns_ref(node->right);
        bool rebind = node->token->type == ASSIGN && left_ref && right_ref;
        //     r = &y      rebind, r now points to y
        //     p1 = p2     copy the pointed value
        if (rebind) {
            node->token->flags |= TOKEN_REBIND;
            want = node->left->declared->value_type;
            node->right->value_type = want;
        }
        if (node->token->type == ASSIGN && !rebind)
            node->right = analyze_copy(node->right, want, false);
        set_literal_type(node->right, want);
        node->right = widen(node->right, want);
        node->value_type = node->left->value_type;
        break;
    }
    case IF: case ELIF: case ELSE: case LOOP: {
        if (node->cond) {
            ura_analyze(node->cond);
        }
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        exit_scope();
        if (node->next)
            ura_analyze(node->next);
        bool cond11 = (node->token->flags & TOKEN_VALUE) && assert_value_if(node);
        if (cond11) {
            node->value_type = branch_value(node)->value_type;
            for (Node *branch = node; branch; branch = branch->next) {
                Node *value = branch_value(branch);
                bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
                gone = gone || leaves(value);
                bool take = value && value->value_type && !gone;
                if (!take)
                    continue;
                Node *copied = analyze_copy(value, node->value_type, false);
                for (int j = 0; copied != value && j < branch->children_count; j++) {
                    if (branch->children[j] == value)
                        branch->children[j] = copied;
                }
            }
        }
        break;
    }
    case FOR: {
        //     for x in list     operator in of list's type
        //
        //     operator in (list &Array<T>, i &i32, item &T) bool
        //
        //     i = 0
        //     while in(&list, &i, &x): body      (in moves i, fills x)
        //
        //     for n in args     args is T[]     i < args.n, n = args[i]
        ura_analyze(node->left);
        Node *iter = node->left;
        Node *item = node->children[0];
        Node *in = NULL;
        if (iter->value_type)
            in = find_fn(NULL, IN, NULL, &iter, 1);
        item->data_type = new_type(INT, 32, false);
        bool packed = in == NULL && pack_iter(iter);
        if (packed) {
            node->left = new_addr(iter);
            node->declared = iter->declared;
            FLAG_PUT(node->token->flags, TOKEN_PACK, true);
            item->data_type = iter->value_type->data_type;
        } else if (assert_loop(node, in)) {
            node->left = new_addr(iter);
            node->declared = in;
            item->data_type = in->params[2]->data_type->data_type;
        }
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_analyze(node->children[i]);
        if (packed) {
            Node *src = new_node(copy_token(node->token, ACCESS));
            src->left = iter;
            src->right = new_node(copy_token(node->token, INT));
            src->right->token->bits = 32;
            src->right->token->num = "0";
            src->right->value_type = new_type(INT, 32, false);
            src->value_type = item->data_type;
            analyze_copy(src, item->data_type, false);
        }
        exit_scope();
        break;
    }
    case MATCH: {
        ura_analyze(node->left);
        Node *subject = node->left->value_type;
        bool ok = assert_match(node);
        bool is_spec = ok && subject && subject->token->type == SPEC;
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            Node *branch = node->children[i];
            if (is_spec)
                analyze_match_spec(branch, subject->declared);
            for (int j = 0; !is_spec && j < branch->params_count; j++) {
                Node *value = branch->params[j];
                ura_analyze(value);
                if (!ok)
                    continue;
                set_literal_type(value, subject);
                branch->params[j] = widen(value, subject);
                //     case "serial":     same as kind == "serial"
                bool is_struct = subject && subject->token->type == STRUCT;
                if (is_struct) {
                    Node *eq = new_node(copy_token(branch->params[j]->token, EQ));
                    eq->left = node->left;
                    eq->right = branch->params[j];
                    ura_analyze(eq);
                    branch->params[j] = eq;
                }
            }
            enter_scope(branch);
            for (int j = 0; j < branch->children_count; j++)
                ura_analyze(branch->children[j]);
            exit_scope();
        }
        exit_scope();
        bool typed = (node->token->flags & TOKEN_VALUE) && assert_value_match(node);
        for (int i = 0; typed && i < node->children_count; i++) {
            Node *value = branch_value(node->children[i]);
            bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
            gone = gone || leaves(value);
            bool has_type = value && value->value_type;
            bool take = has_type && !gone;
            if (take) {
                node->value_type = value->value_type;
                break;
            }
        }
        bool ready = typed && node->value_type;
        for (int i = 0; ready && i < node->children_count; i++) {
            Node *branch = node->children[i];
            Node *value = branch_value(branch);
            bool gone = value && includes(value->token->type, RETURN, BRK, CNT, DECLARE, NULL);
            gone = gone || leaves(value);
            bool take = value && value->value_type && !gone;
            if (!take)
                continue;
            Node *copied = analyze_copy(value, node->value_type, false);
            for (int j = 0; copied != value && j < branch->children_count; j++) {
                if (branch->children[j] == value)
                    branch->children[j] = copied;
            }
        }
        break;
    }
    case BRK: case CNT: {
        //     while:          break / continue -> this loop
        //     match x:        break            -> this match
        for (int i = ura.scopes_count - 1; ; i--) {
            bool cond12 = i >= 0 && !node->declared;
            if (!cond12) break;
            Type type = ura.scopes[i]->token->type;
            bool is_match = type == MATCH && node->token->type == BRK;
            bool cond13 = includes(type, LOOP, FOR, NULL) || is_match;
            if (cond13)
                node->declared = ura.scopes[i];
        }
        break;
    }
    default: break;
    }
    // clang-format on
}

// NORMALIZE
Node *new_clean(Node *target) {
    bool is_format = target->token->type == FORMAT;
    bool cond0 = is_format || needs_clean(target->value_type);
    if (!cond0)
        return NULL;
    Node *clean = new_node(copy_token(NULL, CLEAN));
    clean->declared = target;
    return clean;
}

Node *new_hold(Node *value) {
    Node *hold = new_node(copy_token(NULL, HOLD));
    append(hold->children, value);
    hold->value_type = value->value_type;
    append(ura.holds, hold);
    return hold;
}

//     fn f():                             fn f():
//         a String = "hi"                     a String = "hi"
//         a = "bye"                           a = "bye"         <- CLEAN(a)
//         if x:                               if x:
//             return 1          ->                clean(a)
//         print(make().id)                        return 1
//                                             t = hold make()
//                                             print(t.id)
//                                             clean(t)
//                                             clean(a)
//
//     mod m: fn g()           ->   "m.g"
//     fn outer: fn inner()    ->   "outer.inner"  + hidden & params
void ura_normalize(Node *node) {
    Type kind = node->token->type;
    Node *until = NULL;
    Node *moved = NULL;
    bool is_exit = false;
    bool is_body = includes(kind, FN_DEC, IF, ELIF, ELSE, LOOP, NULL);
    is_body = is_body || includes(kind, FOR, CASE, DEFAULT, NULL);
    // clang-format off
    switch (kind) {
    case SCOPE: {
        Node **old = node->children;
        long count = node->children_count;
        zero_init(node->children);
        for (long i = 0; i < count; i++) {
            if (old[i]->token->type == MODULE)
                ura_normalize(old[i]);
            else
                append(node->children, old[i]);
        }
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        break;
    }
    case MODULE: {
        //     mod math: fn add()     ->  "math.add"
        char *path = fmt("%s.", node->token->name);
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            Type type = child->token->type;
            bool is_named = includes(type, FN_DEC, DECLARE, MODULE, TYPE_ALIAS, NULL);
            if (is_named)
                child->token->name = fmt("%s%s", path, child->token->name);
            if (type == MODULE)
                ura_normalize(child);
            else
                append(ura.tree->children, child);
        }
        break;
    }
    case STRUCT: case ENUM: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            bool is_static = child->token->type == DECLARE && (child->token->flags & TOKEN_PUB);
            if (!is_static)
                ura_normalize(child);
        }
        break;
    }
    case ASSIGN: {
        //     a = make()     CLEAN old a after RHS, before store
        //     first write    skip
        //     Array[i]       operator []     CLEAN child
        bool unpack = (node->token->flags & TOKEN_UNPACK);
        if (unpack) {
            ura_normalize(node->right);
            for (int i = 0; i < node->children_count; i++)
                ura_normalize(node->children[i]);
            break;
        }
        ura_normalize(node->left);
        ura_normalize(node->right);
        bool is_first = node->left->token->type == DECLARE || (node->token->flags & TOKEN_REBIND);
        bool is_raw = node->left->token->type == ACCESS && node->left->left;
        Node *base = is_raw ? node->left->left->value_type : NULL;
        is_raw = is_raw && base && base->token->type == ARRAY;
        bool cond8 = !is_first && !is_raw;
        if (cond8) {
            Node *clean = new_clean(node->left);
            if (clean)
                append(node->children, clean);
        }
        break;
    }
    case ADD_ASSIGN: case SUB_ASSIGN: case MUL_ASSIGN: case DIV_ASSIGN:
    case MOD_ASSIGN: case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN:
    case ADD: case SUB: case MUL: case DIV: case MOD: case BAND: case BOR: case BXOR:
    case LSHIFT: case RSHIFT: case EQ: case NQ: case GT: case LT: case GE: case LE:
    case AND: case OR: {
        ura_normalize(node->left);
        ura_normalize(node->right);
        break;
    }
    case NOT: case NEG: case BNOT: case CAST: case ATTR: case ANY: {
        if (node->left)
            ura_normalize(node->left);
        break;
    }
    case ALLOCATOR: {
        ura_normalize(node->left);
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        break;
    }
    case RUN: {
        //     job     lift to outer.N.job, body becomes a call
        ura_normalize(node->left);
        Node *job = NULL;
        if (node->children_count == 1)
            job = node->children[0];
        bool is_job = job && job->token->type == FN_DEC;
        if (!is_job)
            break;
        Node *outer = find_scope(FN_DEC);
        char *base = outer ? outer->token->name : "job";
        job->token->name = fmt("%s.%d.job", base, node->token->line);
        append(ura.tree->children, job);
        Node *call = new_node(copy_token(job->token, FN_CALL));
        call->token->name = job->token->name;
        call->declared = job;
        zero_init(node->children);
        append(node->children, call);
        ura_normalize(call);
        Node *pool = node->left;
        bool is_call = pool && pool->token->type == FN_CALL && pool->value_type;
        bool cond0 = is_call && !returns_ref(pool);
        bool cond1 = cond0 && needs_clean(pool->value_type);
        if (cond1)
            node->left = new_hold(pool);
        break;
    }
    case ACCESS: {
        ura_normalize(node->left);
        if (node->right)
            ura_normalize(node->right);
        break;
    }
    case ADDR: case DOT: {
        //     &make()     make().id     hold, clean after the line
        for (int i = ura.holds_count - 1; i >= 0; i--) {
            bool cond0 = ura.holds[i]->token->type == HOLD;
            bool cond1 = cond0 && ura.holds[i]->children[0] == node->left;
            if (cond1)
                node->left = ura.holds[i];
        }
        ura_normalize(node->left);
        Type left = node->left->token->type;
        bool is_addr = includes(left, ID, DOT, ACCESS, HOLD, NULL);
        is_addr = is_addr || returns_ref(node->left);
        if (!is_addr)
            node->left = new_hold(node->left);
        break;
    }
    case ID: {
        //     inside bump     count means the hidden param &count
        Node *fn = find_scope(FN_DEC);
        if (fn == NULL)
            break;
        Node **list = arena_alloc(ura.captures_count, sizeof(Node *));
        int captured = capture_from(list, fn);
        int hidden = fn->params_count - captured;
        for (int i = 0; i < captured; i++) {
            if (list[i] == node->declared)
                node->declared = fn->params[hidden + i];
        }
        break;
    }
    case FN_CALL: case FORMAT: case ARRAY_VALUE: case STRUCT_VALUE:
    case SPEC_VALUE: case COPY: case CLEAN: case ASSERT: {
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            //     get("/x") Res: body     lift handler, pass the name
            if (kind == FN_CALL && child->token->type == FN_DEC) {
                Node *outer = find_scope(FN_DEC);
                char *base = outer ? outer->token->name : "main";
                child->token->name = fmt("%s.%d.handler", base, child->token->line);
                append(ura.tree->children, child);
                Node *id = new_node(copy_token(child->token, ID));
                id->token->name = child->token->name;
                id->declared = child;
                id->value_type = child->value_type;
                node->children[i] = id;
                continue;
            }
            bool slot = kind == ARRAY_VALUE && child->token->type == ASSIGN && child->left;
            slot = slot && child->left->token->type == ARRAY_VALUE;
            slot = slot && child->left->children_count == 1;
            if (slot) {
                ura_normalize(child->left->children[0]);
                ura_normalize(child->right);
                continue;
            }
            ura_normalize(child);
        }
        if (kind == FORMAT)
            append(ura.holds, node);
        Node *callee = NULL;
        if (kind == FN_CALL)
            callee = node->declared;
        Node **list = arena_alloc(ura.captures_count, sizeof(Node *));
        int captured = 0;
        //     bump()     ->  bump(&count)
        if (callee)
            captured = capture_from(list, callee);
        for (int i = 0; i < captured; i++) {
            Node *decl = list[i];
            Node *id = new_node(copy_token(decl->token, ID));
            id->declared = decl;
            id->value_type = decl->value_type;
            if (decl->value_type->token->type == REF)
                id->value_type = decl->value_type->data_type;
            ura_normalize(id);
            append(node->children, new_addr(id));
        }
        break;
    }
    case MATCH: {
        ura_normalize(node->left);
        //     match make():     value needs memory, case names point into it
        Node *subject = node->left->value_type;
        bool is_spec = subject && subject->token->type == SPEC;
        Type left = node->left->token->type;
        bool cond0 = is_spec && !includes(left, ID, DOT, ACCESS, HOLD, NULL);
        if (cond0)
            node->left = new_hold(node->left);
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_normalize(node->children[i]);
        exit_scope();
        break;
    }
    case RETURN: case BRK: case CNT: {
        //     return / break     clean scopes up to the jump
        is_exit = true;
        until = node->declared;
        if (kind == RETURN) {
            until = find_scope(FN_DEC);
            if (node->left)
                ura_normalize(node->left);
            //     return make().id     temps die before the return
            for (int i = ura.holds_count - 1; i >= 0; i--) {
                Node *clean = new_clean(ura.holds[i]);
                if (clean == NULL)
					continue;
				append(node->children, clean);
            }
        }
        bool cond2 = kind == RETURN && node->left && node->left->token->type == ID;
        //     return a     moved out, no clean here
        if (cond2)
            moved = node->left->declared;
        break;
    }
    case FN_DEC: case IF: case ELIF: case ELSE: case LOOP: case FOR: case CASE:
    case DEFAULT: {
        bool is_test = includes(kind, IF, ELIF, LOOP, NULL);
        bool cond3 = is_test && node->cond;
        if (cond3)
            ura_normalize(node->cond);
        if (kind == FOR)
            ura_normalize(node->left);
        if (kind == CASE) {
            for (int i = 0; i < node->params_count; i++)
                ura_normalize(node->params[i]);
        }
        enter_scope(node);
        Node **list = arena_alloc(ura.captures_count, sizeof(Node *));
        int captured = 0;
        if (kind == FN_DEC)
            captured = capture_from(list, node);
        //     fn bump()  captures [count]     ->  fn bump(count &i32)
        for (int i = 0; i < captured; i++) {
            Node *decl = list[i];
            Node *type = decl->value_type;
            if (type->token->type != REF) {
                type = new_type(REF, 0, false);
                type->data_type = decl->value_type;
            }
            Node *param = new_node(copy_token(decl->token, PARAM));
            param->data_type = type;
            param->value_type = type;
            append(node->params, param);
        }
        for (int i = 0; ; i++) {
            bool cond4 = kind == FN_DEC && i < node->params_count;
            if (!cond4) break;
            append(node->cleans, node->params[i]);
        }
        int start = 0;
        if (kind == FOR)
            start = 1;
        bool is_done = false;
        for (int i = start; ; i++) {
            bool cond5 = i < node->children_count && !is_done;
            if (!cond5) break;
            int before = ura.holds_count;
            Node *child = node->children[i];
            //     fn outer: fn inner()     inner goes to the top as "outer.inner"
            if (includes(child->token->type, FN_DEC, PROTO, NULL)) {
                Node *outer = find_scope(FN_DEC);
                char *name = fmt("%s.%s", outer->token->name, child->token->name);
                if (child->token->type == FN_DEC)
                    child->token->name = name;
                append(ura.tree->children, child);
                Node **at = node->children + i;
                int tail = node->children_count - i - 1;
                memmove(at, at + 1, tail * sizeof(Node *));
                node->children_count--;
                i--;
                continue;
            }
            ura_normalize(child);
            bool is_call = child->token->type == FN_CALL && child->value_type;
            is_call = is_call && !returns_ref(child);
            bool cond6 = is_call && needs_clean(child->value_type);
            //     make()     result held, cleaned below
            if (cond6)
                node->children[i] = child = new_hold(child);
            Node *decl = child;
            if (child->token->type == ASSIGN)
                decl = child->left;
            if (child->token->type == FOR)
                decl = child->children[0];
            if (decl->token->type == DECLARE)
                append(node->cleans, decl);
            is_done = includes(child->token->type, RETURN, BRK, CNT, NULL);
            //     line i    clean(t2)  clean(t1)    line i+1
            Node **made = arena_alloc(ura.holds_count - before + 1, sizeof(Node *));
            int count = 0;
            for (int k = ura.holds_count - 1; k >= before; k--) {
                Node *clean = new_clean(ura.holds[k]);
                if (clean)
                    made[count++] = clean;
            }
            for (int k = 0; k < count; k++)
                append(node->children, NULL);
            int tail = node->children_count - count - i - 1;
            Node **from = node->children + i + 1;
            memmove(from + count, from, tail * sizeof(Node *));
            memcpy(from, made, count * sizeof(Node *));
            i += count;
            ura.holds_count = before;
        }
        is_exit = !is_done;
        until = node;
        break;
    }
    default: break;
    }
    // clang-format on
    //     end / return / break / continue
    //     scopes inside out, newest first, until `until`
    //     return a     skip a
    int top = ura.scopes_count - 1;
    if (!is_exit)
        top = -1;
    for (int i = top; i >= 0; i--) {
        Node *scope = ura.scopes[i];
        for (int j = scope->cleans_count - 1; j >= 0; j--) {
            Node *item = scope->cleans[j];
            Node *clean = new_clean(item);
            bool cond7 = item == moved || clean == NULL;
            if (cond7)
                continue;
            append(node->children, clean);
        }
        if (scope == until)
            break;
    }
    if (is_body)
        exit_scope();
    bool is_branch = includes(kind, IF, ELIF, NULL);
    if (is_branch && node->next)
        ura_normalize(node->next);
}
