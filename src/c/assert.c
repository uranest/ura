#include "./header.h"

// ASSERTS
// Every error of the compiler is made in this file. Two kinds of code:
//
//     assert_*      small checks, called from analyze and from ura_assert
//     ura_assert    one walk over the tree after analyze (bottom of file)
//
// An error never stops the compiler: it goes on a list and we keep going,
// so one run shows every error. main prints the list after the pass.
//
// Every assert_* returns false on an error, so a caller can write:
//
//     if (bad)
//         return assert_error(token, "can't do that", "do this instead");
bool assert_error_at(ucgFile *file, int s, int e, char *msg, char *fix) {
    ucg_add(file, s, e, msg);
    if (fix)
        ucg_help("%s", fix);
    return false;
}

bool assert_error(Token *token, char *msg, char *fix) {
    return assert_error_at(token->file, token->s, token->e, msg, fix);
}

bool assert_true(bool ok, Token *token, char *msg, char *fix) {
    return ok || assert_error(token, msg, fix);
}

bool assert_targs(Node *template, Node *args) {
    int want = template->params_count;
    int got = args->children_count;
    if (got == want)
        return true;
    char *declared = "";
    for (int i = 0; i < want; i++) {
        char *param = template->params[i]->token->name;
        declared = fmt("%s%s%s", declared, i ? ", " : "", param);
    }
    char *plural = "s";
    if (want == 1)
        plural = "";
    char *form = "'%s' takes %d type argument%s, got %d";
    char *fix = fmt("it is declared 'template<%s>'", declared);
    assert_error(args->token, fmt(form, args->token->name, want, plural, got), fix);
    return false;
}

void assert_unexpected(Token *token) {
    ucgFile *file = token->file;
    int s = token->s;
    int e = token->e;
    assert_error_at(file, s, e, fmt("unexpected '%.*s'", e - s, file->buff + s), NULL);
}

// Does a number written in the code fit in its type?
//
//     x u8 = 300      error: 300 doesn't fit in u8
//                     help: u8 goes from 0 to 255
//     x i8 = -128     ok: a minus side goes one further than the plus side
//
//     type   bits used   max      min
//     u8     8           255      0
//     i8     7 (sign)    127      -128
//
// Types over 64 bits are not checked: the number would not fit in C.
void assert_fit(Node *literal, Node *type) {
    Token *token = literal->token;
    Token *kind = type->token;
    if (kind->bits > 64)
        return;
    int bits = kind->bits;
    if (!(kind->flags & TOKEN_UINT))
        bits--;
    unsigned long long max = bits == 64 ? ~0ULL : (1ULL << bits) - 1;
    unsigned long long limit = max;
    char *digits = token->num;
    if (digits[0] == '-') {
        digits++;
        limit = (kind->flags & TOKEN_UINT) ? 0 : max + 1;
    }
    unsigned long long number = strtoull(digits, NULL, 10);
    if (number <= limit)
        return;
    long long min = (kind->flags & TOKEN_UINT) ? 0 : -(long long)max - 1;
    char *fix = fmt("%T goes from %lld to %llu", type, min, max);
    assert_error(token, fmt("%s doesn't fit in %T", token->num, type), fix);
}

void assert_type(Node *value, Node *expected) {
    Node *found = value->value_type;
    Token *token = value->token;
    bool is_call = value->token->type == FN_CALL && value->declared;
    bool is_void = expected && is_call && value->declared->ret_type == NULL;
    if (is_void)
        assert_error(token, fmt("expected '%T', found 'void'", expected), NULL);
    bool is_same = same_type(found, expected);
    bool is_wrong = !is_void && !is_same;
    if (is_wrong) {
        // fn foo(v &i32) called as foo(a): the types are one & apart,
        // so tell the user to write foo(&a)
        char *fix = NULL;
        bool is_ref = expected && expected->token->type == REF;
        bool is_id = value->token->type == ID;
        bool cond0 = is_ref && is_id && same_type(found, expected->data_type);
        if (cond0)
            fix = fmt("pass its address: &%s", token->name);
        // &c where an i8[] goes, or an i32[] where a &i32 goes: one value and
        // many are not the same thing, so the cast is written
        bool is_array = expected && found && expected->token->type == ARRAY;
        bool is_pair = is_array && found->token->type == REF;
        is_pair = is_pair || (is_ref && found && found->token->type == ARRAY);
        bool cond1 = is_pair && same_type(found->data_type, expected->data_type);
        Node *name = value;
        if (value->token->type == ADDR)
            name = value->left;
        char *sign = "";
        if (value->token->type == ADDR)
            sign = "&";
        bool cond2 = cond1 && name->token->type == ID;
        if (cond2)
            fix = fmt("write it: %s%s as %T", sign, name->token->name, expected);
        char *msg = fmt("expected '%T', found '%T'", expected, found);
        assert_error(token, msg, fix);
    }
}

void assert_operation(Node *node) {
    Node *ltype = node->left->value_type;
    Node *rtype = node->right->value_type;
    Token *token = node->token;
    Type kind = token->type;
    if (base_op[kind])
        kind = base_op[kind];
    bool is_bit = includes(kind, BAND, BOR, BXOR, LSHIFT, RSHIFT, NULL);
    bool is_float = ltype && ltype->token->type == FLOAT;
    char *op = fmt("%.*s", token->e - token->s, token->file->buff + token->s);
    bool cond0 = is_bit && is_float;
    if (cond0) {
        char *msg = fmt("can't apply '%s' to '%T'", op, ltype);
        assert_error(token, msg, "bitwise operators work on integers");
    }
    bool is_same = same_type(ltype, rtype);
    bool is_wrong = !cond0 && !is_same;
    if (is_wrong) {
        char *msg = fmt("can't apply '%s' to '%T' and '%T'", op, ltype, rtype);
        assert_error(token, msg, NULL);
    }
}

void assert_copy(Node *value, Node *type) {
    Token *token = value->token;
    char *msg = "'%T' can't be copied: it has operator clean and no operator =";
    char *fix = "define operator = (left &%T, right &%T), or take it as &%T";
    if (type->token->type == SPEC) {
        msg = "'%T' can't be copied: a case holds something that needs a clean";
        fix = "move it (return it, or pass it straight on), or take it as &%T";
    }
    assert_error(token, fmt(msg, type), fmt(fix, type, type, type));
}

bool assert_loop(Node *node, Node *in) {
    Node *type = node->left->value_type;
    bool cond0 = in || type == NULL;
    if (cond0)
        return in != NULL;
    Token *token = node->left->token;
    char *fix = "add it, like: operator in (value &%T, i &i32, x &i32) bool:";
    return assert_error(token, fmt("can't loop over '%T'", type), fmt(fix, type));
}

bool assert_operator(Node *node, Node *fn) {
    Node *right = node->right->value_type;
    bool cond0 = fn || right == NULL;
    if (cond0)
        return fn != NULL;
    Token *token = node->token;
    Node *left = node->left->value_type;
    char *buff = token->file->buff;
    char *op = fmt("%.*s", token->e - token->s, buff + token->s);
    char *msg = "'%T' has no operator '%s' that takes '%T'";
    char *ret = fmt(" %T", left);
    if (includes(token->type, EQ, NQ, GT, LT, GE, LE, NULL))
        ret = " bool";
    if (base_op[token->type])
        ret = "";
    char *fix = "add it, like: operator %s (left &%T, right &%T)%s:";
    char *help = fmt(fix, op, left, right, ret);
    return assert_error(token, fmt(msg, left, op, right), help);
}

bool assert_found(Token *token, void *found, char *kind, char *fix) {
    if (found)
        return true;
    char *help = fmt("declare it first, like: %s", fix);
    return assert_error(token, fmt("%s '%s'", kind, token->name), help);
}

bool assert_name(Node *node) {
    Token *token = node->token;
    Node *declared = node->declared;
    bool cond0 = declared && declared->value_type == NULL;
    if (cond0) {
        char *msg = "'%s' is used before its declaration, on line %d";
        char *fix = "move the declaration above this line";
        return assert_error(token, fmt(msg, token->name, declared->token->line), fix);
    }
    if (declared)
        return true;
    if (find_named(MODULE, token->name)) {
        char *fix = fmt("reach its members with ::, like: %s::name", token->name);
        assert_error(token, fmt("'%s' is a mod, not a value", token->name), fix);
        return false;
    }
    char *fix = fmt("%s i32 = 0", token->name);
    return assert_found(token, NULL, "undeclared variable", fix);
}

bool pub_in_struct(Node *scope, Node *decl) {
    if (scope == NULL)
        return false;
    for (int i = 0; i < scope->children_count; i++) {
        Node *child = scope->children[i];
        if (scope->token->type == STRUCT && child == decl)
            return true;
        bool nest = includes(child->token->type, STRUCT, MODULE, NULL);
        if (nest && pub_in_struct(child, decl))
            return true;
    }
    return false;
}

void assert_attrs(Node *node) {
    Token *token = node->token;
    if (node->children_count == 0) {
        char *fix = "add one, like: x i32";
        assert_error(token, fmt("struct '%s' has no attributes", token->name), fix);
    }
    for (int i = 0; i < node->children_count; i++) {
        Node *item = node->children[i];
        Token *child = item->token;
        bool is_static = child->type == ASSIGN && item->left;
        is_static = is_static && item->left->token->type == DECLARE;
        is_static = is_static && (item->left->token->flags & TOKEN_PUB);
        bool is_known = includes(child->type, DECLARE, FN_DEC, STRUCT, PUB, NULL);
        is_known = is_known || is_static;
        bool is_id = child->type == ID;
        char *msg = "a struct holds only attributes and methods";
        if (is_id)
            assert_error(child, fmt("attribute '%s' needs a type", child->name), NULL);
        bool is_other = !is_id && !is_known;
        if (is_other)
            assert_error(child, msg, NULL);
    }
}

bool assert_member(Node *node) {
    Token *name = node->right->token;
    bool has_name = includes(name->type, ID, FN_CALL, NULL);
    char *msg = "expected an attribute or method name after '.'";
    return has_name || assert_error(node->token, msg, "write it like: item.name");
}

bool assert_value(Node *value, Token *after) {
    Token *token = value->token;
    bool is_match = token->type == MATCH && (value->token->flags & TOKEN_VALUE);
    bool is_value = !includes(token->type, RETURN, BRK, CNT, LOOP, FOR, MATCH, NULL);
    is_value = is_value || is_match;
    if (is_value)
        return true;
    char *text = fmt("%.*s", after->e - after->s, after->file->buff + after->s);
    return assert_error(after, fmt("expected a value after '%s'", text), NULL);
}

bool assert_target(Node *node) {
    Token *token = node->left->token;
    bool is_target = includes(token->type, ID, DECLARE, DOT, ACCESS, NULL);
    is_target = is_target || returns_ref(node->left);
    char *fix = "assign to a variable, an attribute or an item";
    return is_target || assert_error(token, "can't assign to a value", fix);
}

bool assert_unary(Node *node) {
    Token *token = node->token;
    Node *type = node->left->value_type;
    if (type == NULL)
        return false;
    bool is_number = includes(type->token->type, INT, FLOAT, NULL);
    bool is_bitwise = token->type == BNOT && type->token->type != INT;
    char *op = fmt("%.*s", token->e - token->s, token->file->buff + token->s);
    char *msg = fmt("can't apply '%s' to '%T'", op, type);
    bool ok = is_number && !is_bitwise;
    return ok || assert_error(token, msg, NULL);
}

// Is this name already declared in the same scope, above it?
//
//     fn add(a i32, b i32) i32:
//         a i32 = 5         error: 'a' is already declared (a param)
//                           help: use a = 5
//
// We walk the params first, then the children, and stop at the node
// itself: only the names above it can clash.
//
// Functions are different: two "add" are fine when the params differ.
//
//     fn add(a i32) i32       ok
//     fn add(a f32) f32       ok, other params
//     fn add(a i32) i64       error: same params, only the return differs
void assert_unique(Node *node) {
    Token *token = node->token;
    Node *scope = ura.tree;
    if (ura.scopes_count)
        scope = ura.scopes[ura.scopes_count - 1];
    // a mod global is declared in the mod. main only stores its first value,
    // so max::i32Type and min::i32Type can share the field name.
    bool skip_mod = (token->flags & TOKEN_MOD) && includes(scope->token->type, FN_DEC, PROTO, NULL);
    if (skip_mod)
        return;
    int params = 0;
    if (includes(scope->token->type, FN_DEC, PROTO, NULL))
        params = scope->params_count;
    bool is_var = includes(token->type, DECLARE, PARAM, NULL);
    bool is_fn = includes(token->type, FN_DEC, PROTO, NULL);
    bool is_type = includes(token->type, STRUCT, SPEC, ENUM, NULL);

    for (int i = 0; i < params + scope->children_count; i++) {
        Node *other = NULL;
        if (i < params)
            other = scope->params[i];
        else
            other = scope->children[i - params];
        if (other->token->type == ASSIGN)
            other = other->left;
        if (other == node)
            return;
        if ((other->token->flags & TOKEN_MOD))
            continue;

        Type type = other->token->type;
        bool is_kind = type == token->type;
        is_kind = is_kind || (is_var && includes(type, DECLARE, PARAM, NULL));
        bool is_other_type = includes(type, STRUCT, SPEC, ENUM, NULL);
        is_kind = is_kind || (is_type && is_other_type);
        bool is_clash = is_kind && strcmp2(other->token->name, token->name);
        bool cond0 = is_clash && is_fn;
        if (cond0)
            is_clash = same_params(other, node);
        if (!is_clash)
            continue;

        char *msg = "'%s' is already declared, on line %d";
        bool is_struct = token->type == STRUCT && type == STRUCT;
        if (is_struct)
            msg = "struct '%s' is already declared, on line %d";
        if (is_fn)
            msg = "'%s' is already defined with these parameters";
        bool cond1 = is_fn && (other->ret_type == NULL) != (node->ret_type == NULL);
        bool cond2 = is_fn && !same_type(other->ret_type, node->ret_type);
        bool cond3 = cond1 || cond2;
        if (cond3)
            msg = "'%s' can't be overloaded on its return type";
        // "a i32 = 5": take the "= 5" from the rest of the line for the help
        char *rest = token->file->buff + token->e;
        rest = fmt("%.*s", (int)strcspn(rest, "\n"), rest);
        char *value = strchr(rest, '=');
        char *fix = NULL;
        bool cond4 = is_var && value;
        if (cond4)
            fix = fmt("use %s %s", token->name, value);
        assert_error(token, fmt(msg, token->name, other->token->line), fix);
        return;
    }
}

// struct child from parent: is parent a real struct, and no loop?
//
//     struct A from A        error: 'A' can't inherit itself
//     struct A from B        walk up from B: B -> C -> A
//     struct B from C        we meet A again, so it is a loop:
//     struct C from A        error: 'A' can't inherit itself through 'B'
//
// head is the token index of the parent struct, -1 when there is none.
bool assert_parent(Token *parent, Token *child, int head) {
    bool is_self = strcmp2(parent->name, child->name);
    char *name = NULL;
    if (head >= 0)
        name = ura.tokens[head]->parent;
    bool is_loop = false;
    while (true) {
        bool cond0 = name && !is_loop;
        if (!cond0) break;
        is_loop = strcmp2(name, child->name);
        int at = find_struct(name);
        name = NULL;
        if (at >= 0)
            name = ura.tokens[at]->parent;
    }
    char *form = "'%s' can't inherit itself through '%s'";
    char *msg = fmt(form, child->name, parent->name);
    if (is_self)
        msg = fmt("'%s' can't inherit itself", parent->name);
    if (head < 0)
        msg = fmt("no struct named '%s' to take from", parent->name);
    bool ok = !is_self && !is_loop && head >= 0;
    return ok || assert_error(parent, msg, NULL);
}

// Does outer hold inner, by value, at any depth?
//
//     struct A:          A holds B, B holds A:
//         b B            the size of A needs the size of A. No end.
//     struct B:
//         a A            a &A or an A[] is fine: a pointer has a fixed size
//
// seen keeps the structs we already opened, so A -> B -> B -> ... stops.
bool holds_struct(Node *seen, Node *outer, Node *inner) {
    for (int i = 0; i < outer->children_count; i++) {
        Node *attr = outer->children[i];
        Node *type = attr->data_type;
        bool is_attr = attr->token->type == DECLARE && !(attr->token->flags & TOKEN_PUB);
        bool is_struct = is_attr && type && type->token->type == STRUCT;
        bool cond0 = !is_struct || type->declared == NULL;
        if (cond0)
            continue;
        Node *held = type->declared;
        if (held == inner)
            return true;
        bool is_seen = false;
        for (int j = 0; j < seen->children_count; j++)
            is_seen = is_seen || seen->children[j] == held;
        if (is_seen)
            continue;
        append(seen->children, held);
        if (holds_struct(seen, held, inner))
            return true;
    }
    return false;
}

void assert_size(Node *node) {
    Token *token = node->token;
    if (!holds_struct(new_node(node->token), node, node))
        return;
    char *fix = "hold an array or a ref instead, so the size stays finite";
    assert_error(token, fmt("struct '%s' can't contain itself", token->name), fix);
}

Node *assert_struct_type(Node *expr) {
    Node *type = expr->value_type;
    if (type && type->token->type == REF)
        type = type->data_type;
    bool is_struct = type && type->token->type == STRUCT && type->declared;
    if (is_struct)
        return type;
    return NULL;
}

bool assert_allocator(Node *expr) {
    if (assert_struct_type(expr))
        return true;
    return assert_error(expr->token, "@heap takes a struct",
        "pass a struct, or a ref to one");
}

bool assert_pool(Node *expr) {
    Node *type = assert_struct_type(expr);
    bool has_submit = type && find_fn(type->declared, NONE, "submit", NULL, 0);
    if (has_submit)
        return true;
    return assert_error(expr->token, "@run takes a worker pool",
        "a value with submit");
}

bool assert_struct(Node *node) {
    Token *token = node->token;
    Node *type = node->left->value_type;
    if (type == NULL)
        return false;
    // b.at.x: at is &Point, read through the ref
    if (type->token->type == REF)
        type = type->data_type;
    bool is_struct = type && type->token->type == STRUCT;
    if (is_struct)
        return type->declared != NULL;
    return assert_error(token, fmt("'%T' has no attributes", type), NULL);
}

// Shape::nope, or Shape::circle with the wrong number of values. A case is
// always written with (), and in a match the names can be left out:
// case rect(): takes a rect and reads nothing
bool assert_case(Node *node, Node *spec, bool is_match) {
    Token *token = node->token;
    char *owner = spec->token->name;
    Node *found = node->declared;
    if (token->type != FN_CALL) {
        char *msg = fmt("'%s' is a case, write it with ()", token->name);
        char *fix = fmt("%s::%s()", owner, token->name);
        if (is_match)
            fix = fmt("case %s():", token->name);
        return assert_error(token, msg, fix);
    }
    if (found == NULL) {
        char *msg = fmt("'%s' has no case '%s'", owner, token->name);
        char *fix = fmt("add it: spec %s: %s()", owner, token->name);
        return assert_error(token, msg, fix);
    }
    int want = found->params_count;
    int got = node->children_count;
    bool is_skipped = is_match && got == 0;
    bool ok = got == want || is_skipped;
    if (ok)
        return true;
    char *plural = "s";
    if (want == 1)
        plural = "";
    char *form = "'%s' holds %d value%s, found %d";
    char *msg = fmt(form, token->name, want, plural, got);
    char *fix = fmt("write them all, like: %s::%s(...)", owner, token->name);
    return assert_error(token, msg, fix);
}

// p.z or {z: 1} on a struct with no z
bool assert_attr(Node *decl, Token *name, Node *attr) {
    char *owner = decl->token->name;
    if (attr && (attr->token->flags & TOKEN_PUB)) {
        char *fix = fmt("read it like: %s::%s", owner, name->name);
        assert_error(name, fmt("'%s' is a static variable", name->name), fix);
        return false;
    }
    if (attr)
        return true;
    if (decl->token->string)
        owner = decl->token->string;
    assert_error(name, fmt("'%s' has no attribute '%s'", owner, name->name), NULL);
    return false;
}

bool assert_receiver(Node *node) {
    Token *token = node->token;
    Node *type = node->children[0]->value_type;
    if (type == NULL)
        return false;
    Node *got = type;
    if (type->token->type == REF)
        got = type->data_type;
    bool is_named = got && includes(got->token->type, STRUCT, ENUM, NULL);
    if (is_named)
        return got->declared != NULL;
    Node *shown = got;
    if (shown == NULL)
        shown = type;
    return assert_error(token, fmt("'%T' has no methods", shown), NULL);
}

// Point::x is not a call and not a pub variable.
bool assert_pub(Token *token, char *owner) {
    char *fix = fmt("call a pub fn, like: %s::new()", owner);
    char *name = token->name;
    if (name == NULL)
        name = "";
    char *msg = fmt("'%s' has no pub variable or call '%s'", owner, name);
    return assert_error(token, msg, fix);
}

// Checks a call after find_fn. scope is the struct or mod named before ::
//
//     Vec::push(1)       push is a method, it needs a value: v.push(1)
//     v.make()           make is 'pub fn' (static): Vec::make()
//     v.nope()           Vec has no method 'nope'
//     math::nope()       math has no function 'nope'
//     nope()             undeclared function 'nope'
//     add(1)             'add' expects 2 arguments, found 1
//
// A method call has the receiver as argument 0: v.push(1) is push(v, 1).
// self takes it out of the counts, so the user sees the numbers they wrote.
bool assert_call(Node *node, Node *scope) {
    Token *token = node->token;
    int self = 0;
    if ((token->flags & TOKEN_METHOD))
        self = 1;
    Node *fn = node->declared;
    bool is_static = fn && (fn->token->flags & TOKEN_PUB);
    bool is_owner = scope && includes(scope->token->type, STRUCT, ENUM, NULL);
    bool is_instance = fn && is_owner && !is_static;
    if (is_instance) {
        char *owner = scope->token->name;
        char *fix = "call it on a value, or declare it 'pub fn' to make it static";
        assert_error(token, fmt("'%s::%s' needs a receiver", owner, token->name), fix);
        return false;
    }
    bool cond0 = is_static && (token->flags & TOKEN_METHOD);
    if (cond0) {
        Node *type = node->children[0]->value_type;
        if (type && type->token->type == REF)
            type = type->data_type;
        char *owner = type->declared->token->name;
        char *fix = fmt("call it with ::, like: %s::%s()", owner, token->name);
        char *msg = fmt("'%s' is a 'pub fn', so it is static", token->name);
        return assert_error(token, msg, fix);
    }
    bool cond1 = node->declared == NULL && (token->flags & TOKEN_METHOD);
    if (cond1) {
        Node *type = node->children[0]->value_type;
        if (type && type->token->type == REF)
            type = type->data_type;
        char *owner = type->declared->token->name;
        assert_error(token, fmt("'%s' has no method '%s'", owner, token->name), NULL);
        return false;
    }
    bool cond2 = node->declared == NULL && scope;
    if (cond2) {
        char *owner = scope->token->name;
        char *msg = fmt("'%s' has no function '%s'", owner, token->name);
        return assert_error(token, msg, NULL);
    }
    if (node->declared == NULL) {
        char *fix = fmt("declare it first, like: fn %s() i32:", token->name);
        return assert_error(token, fmt("undeclared function '%s'", token->name), fix);
    }
    int expected = node->declared->params_count;
    bool is_varg = (node->declared->token->flags & TOKEN_VARG);
    bool is_pack = (node->declared->token->flags & TOKEN_PACK);
    int least = expected;
    if (is_pack && least > 0)
        least -= 1;
    bool cond3 = is_varg && node->children_count >= expected;
    bool cond5 = is_pack && node->children_count >= least;
    bool cond4 = cond3 || cond5 || expected == node->children_count;
    if (cond4)
        return true;
    char *msg = "'%s' expects %d arguments, found %d";
    if (is_varg || is_pack)
        msg = "'%s' expects at least %d arguments, found %d";
    int found = node->children_count - self;
    int shown = expected - self;
    if (is_pack)
        shown = least - self;
    return assert_error(token, fmt(msg, token->name, shown, found), NULL);
}

bool assert_access(Node *node) {
    Token *token = node->token;
    Node *array = node->left->value_type;
    Node *index = node->right->value_type;
    bool cond0 = array == NULL || index == NULL;
    if (cond0)
        return false;
    if (array->token->type != ARRAY) {
        return assert_error(token, fmt("can't index '%T'", array), NULL);
    }
    if (index->token->type != INT) {
        char *msg = fmt("the index must be an integer, not '%T'", index);
        return assert_error(token, msg, NULL);
    }
    return true;
}

// &x needs something that lives in memory:
//
//     &a   &a[0]   &p.x   &v.get()     ok
//     &5   &(a + b)   &make()          error: no memory to point at
//
// A method call is let through, a plain call is not.
bool assert_address(Node *node) {
    Token *token = node->token;
    Type type = node->left->token->type;
    if (node->left->value_type == NULL)
        return false;
    bool is_written = type == FN_CALL && !(token->flags & TOKEN_METHOD);
    bool cond0 = !is_written && includes(type, ID, ACCESS, DOT, FN_CALL, NULL);
    if (cond0)
        return true;
    char *fix = "use a variable, an item or an attribute, like: &a or &a[0]";
    return assert_error(token, "can't take the address of this", fix);
}

bool assert_match(Node *node) {
    Node *subject = node->left->value_type;
    bool is_known = subject && includes(subject->token->type, INT, ENUM, SPEC, NULL);
    bool ok = is_known || subject == NULL;
    if (!ok) {
        Token *token = node->left->token;
        char *fix = "match works on integers, enums and specs";
        assert_error(token, fmt("can't match on '%T'", subject), fix);
    }
    return ok;
}

// An if used as a value:
//
//     x i32 = if a: 1 elif b: 2 else: 3
//
// It needs an else (or x has no value when all tests fail), every branch
// must give a value, and all values have the type of the first one.
bool assert_value_if(Node *node) {
    Token *token = node->token;
    Node *last = node;
    while (last->next)
        last = last->next;
    if (last->token->type != ELSE) {
        char *fix = "add an else branch, like: if a: 1 else: 2";
        return assert_error(token, "an if used as a value needs an else", fix);
    }
    bool ok = true;
    for (Node *branch = node; branch; branch = branch->next) {
        Node *value = branch_value(branch);
        if (value == NULL) {
            Token *at = branch->token;
            assert_error(at, "this branch gives no value", NULL);
            ok = false;
            continue;
        }
        bool cond0 = ok && branch != node;
        if (cond0)
            assert_type(value, branch_value(node)->value_type);
    }
    return ok;
}

bool assert_value_match(Node *node) {
    bool ok = true;
    Node *first = NULL;
    for (int i = 0; i < node->children_count; i++) {
        Node *branch = node->children[i];
        Node *value = branch_value(branch);
        bool is_decl = value && value->token->type == DECLARE;
        if (is_decl)
            value = NULL;
        bool gone = value && includes(value->token->type, RETURN, BRK, CNT, NULL);
        gone = gone || leaves(value);
        if (gone)
            continue;
        if (value == NULL) {
            assert_error(branch->token, "this branch gives no value", NULL);
            ok = false;
            continue;
        }
        if (first == NULL)
            first = value;
        bool cond0 = ok && first != value;
        if (cond0)
            assert_type(value, first->value_type);
    }
    if (first == NULL) {
        assert_error(node->token, "this match gives no value", NULL);
        return false;
    }
    return ok;
}

// The checks that need the whole tree analyzed first. One walk, top down:
//
//     fn main() i32:            unique name? 'pub' only in a struct?
//         x u8 = 300            unique? fits in u8?
//         if x > 2:             cond is a bool?
//             return x          type is the return type of main?
//         foo(x)                every arg has the type of its param?
//
// The scopes are entered again like in analyze, so assert_unique and
// find_scope see the same scope stack.
// as is a compiler cast (i32 as i8, &T as T[]). A struct is not bits:
//
//     p as i8[]                         error
//     raw = p                           operator =(left &i8[], right &Point)
void assert_cast(Node *node) {
    Node *from = node->left->value_type;
    Node *to = node->value_type;
    if (from == NULL || to == NULL || same_type(from, to))
        return;
    if (is_any(from))
        return;
    bool has_struct = from->token->type == STRUCT || to->token->type == STRUCT;
    if (!has_struct)
        return;
    char *msg = fmt("can't cast '%T' to '%T'", from, to);
    char *fix = fmt("define operator =(left &%T, right &%T), then assign it", to, from);
    assert_error(node->token, msg, fix);
}

void ura_assert(Node *node) {
    Token *token = node->token;
    Type kind = token->type;
    Node *fn = find_scope(FN_DEC);
    bool is_fn = includes(kind, FN_DEC, PROTO, NULL);
    // clang-format off
    switch (kind) {
    case SCOPE: case STRUCT: case MODULE: case FN_DEC: case PROTO: case SPEC: {
        bool is_struct = kind == STRUCT;
        bool is_spec = kind == SPEC;
        bool cond0 = is_struct || is_fn || is_spec;
        if (cond0)
            assert_unique(node);
        bool cond1 = is_fn && (token->flags & TOKEN_PUB);
        if (cond1) {
            Node *scope = NULL;
            if (ura.scopes_count)
                scope = ura.scopes[ura.scopes_count - 1];
            bool is_inside = scope && includes(scope->token->type, STRUCT, ENUM, NULL);
            char *fix = "move it into a struct, or remove 'pub'";
            char *msg = "'pub' is only for methods inside a struct";
            assert_true(is_inside, token, msg, fix);
        }
        bool cond2 = is_fn && token->name && strcmp2(token->name, "operator.clean");
        if (cond2) {
            bool has_one = node->params_count == 1;
            Node *type = NULL;
            if (has_one)
                type = node->params[0]->data_type;
            bool is_ref = type && type->token->type == REF;
            bool is_value = is_ref && type->data_type->token->type == STRUCT;
            bool ok = is_value && node->ret_type == NULL;
            char *msg = "'operator clean' takes one &Struct and returns nothing";
            char *fix = "write it like: operator clean (value &Vec):";
            assert_true(ok, token, msg, fix);
        }
        if (kind != SCOPE)
            enter_scope(node);
        if (is_fn) {
            for (int i = 0; i < node->params_count; i++)
                assert_unique(node->params[i]);
        }
        for (int i = 0; i < node->children_count; i++)
            ura_assert(node->children[i]);
        if (kind != SCOPE)
            exit_scope();
        if (is_struct)
            assert_size(node);
        break;
    }
    case ENUM: {
        assert_unique(node);
        int variants = 0;
        for (int i = 0; i < node->children_count; i++) {
            Node *child = node->children[i];
            if (child->token->type == FN_DEC)
                continue;
            variants++;
            Token *name = child->token;
            Node *value = child->left;
            bool is_int = value && value->token->type == INT;
            is_int = is_int && !(value->token->flags & TOKEN_TYPE);
            Token *at = name;
            if (value)
                at = value->token;
            char *msg = fmt("the value of '%s' must be an integer", name->name);
            bool ok = value == NULL || is_int;
            assert_true(ok, at, msg, NULL);
            for (int j = 0; j < i; j++) {
                bool skip = node->children[j]->token->type == FN_DEC;
                bool is_same = !skip && strcmp2(node->children[j]->token->name, name->name);
                char *twice = fmt("'%s' is already declared", name->name);
                assert_true(!is_same, name, twice, NULL);
            }
        }
        if (variants == 0) {
            char *fix = fmt("add some: enum %s: A, B", token->name);
            assert_error(token, fmt("enum '%s' has no variants", token->name), fix);
        }
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            if (node->children[i]->token->type == FN_DEC)
                ura_assert(node->children[i]);
        }
        exit_scope();
        break;
    }
    case DECLARE: {
        assert_unique(node);
        if ((token->flags & TOKEN_PUB)) {
            bool is_inside = pub_in_struct(ura.tree, node);
            char *fix = "move it into a struct, or remove 'pub'";
            char *msg = "'pub' is only for a fn or a variable inside a struct";
            assert_true(is_inside, token, msg, fix);
        }
        break;
    }
    case INT: {
        bool cond8 = node->value_type && token->num;
        if (cond8)
            assert_fit(node, node->value_type);
        break;
    }
    case RETURN: {
        bool has_value = node->left != NULL;
        bool has_type = fn->ret_type != NULL;
        if (has_value) {
            ura_assert(node->left);
            assert_type(node->left, fn->ret_type);
        }
        bool ok = !has_value || has_type;
        assert_true(ok, token, "this function returns nothing", NULL);
        ok = has_value || !has_type;
        assert_true(ok, token, "expected a value after 'return'", NULL);
        break;
    }
    case BRK: case CNT: {
        bool is_break = kind == BRK;
        char *msg = "continue outside a loop";
        char *fix = "continue only works inside a while";
        if (is_break) {
            msg = "break outside a loop or match";
            fix = "break only works inside a while or a match";
        }
        assert_true(node->declared != NULL, token, msg, fix);
        break;
    }
    case ASSIGN: case ADD_ASSIGN: case SUB_ASSIGN: case MUL_ASSIGN: case DIV_ASSIGN:
    case MOD_ASSIGN: case BAND_ASSIGN: case BOR_ASSIGN: case BXOR_ASSIGN:
    case LSHIFT_ASSIGN: case RSHIFT_ASSIGN:
    case ADD: case SUB: case MUL: case DIV: case MOD: case BAND: case BOR: case BXOR:
    case LSHIFT: case RSHIFT: case EQ: case NQ: case GT: case LT: case GE: case LE:
    case AND: case OR: case ACCESS: {
        ura_assert(node->left);
        if (node->right)
            ura_assert(node->right);
        if (includes(kind, AND, OR, NULL)) {
            assert_type(node->left, bool_type());
            assert_type(node->right, bool_type());
        }
        bool is_math = !includes(kind, AND, OR, ACCESS, ASSIGN, NULL);
        bool cond5 = is_math && node->value_type;
        if (cond5)
            assert_operation(node);
        bool cond6 = kind == ASSIGN && node->value_type;
        if (cond6) {
            Node *want = node->left->value_type;
            // r = &b moves the ref r: the right side must be a &T too
            if ((token->flags & TOKEN_REBIND))
                want = node->left->declared->value_type;
            assert_type(node->right, want);
        }
        break;
    }
    case STRUCT_VALUE: case SPEC_VALUE: {
        // no struct type came from the place:  n i32 = {x: 1}
        if (node->value_type == NULL) {
            char *msg = "a struct value needs a type here";
            char *fix = "give it one, like: p Point = {x: 1}";
            if (node->data_type) {
                msg = fmt("expected '%T', found a struct value", node->data_type);
                fix = NULL;
            }
            assert_error(token, msg, fix);
            break;
        }
        for (int i = 0; i < node->children_count; i++) {
            Node *attr = node->children[i];
            if (attr->left)
                ura_assert(attr->left);
            if (attr->declared && attr->left)
                assert_type(attr->left, attr->declared->data_type);
        }
        break;
    }
    case NOT: case NEG: case BNOT: case CAST: case ADDR: case DOT: case ANY: {
        ura_assert(node->left);
        if (kind == NOT)
            assert_type(node->left, bool_type());
        if (kind == CAST)
            assert_cast(node);
        break;
    }
    case FN_CALL: case FORMAT: case ARRAY_VALUE: case COPY: case CLEAN: {
        for (int i = 0; i < node->children_count; i++) {
            ura_assert(node->children[i]);
            bool cond3 = kind == ARRAY_VALUE && i > 0;
            if (cond3)
                assert_type(node->children[i], node->children[0]->value_type);
            bool cond7 = kind == FN_CALL && node->declared;
            cond7 = cond7 && i < node->declared->params_count;
            if (cond7)
                assert_type(node->children[i], node->declared->params[i]->data_type);
        }
        break;
    }
    case ASSERT: {
        for (int i = 0; i < node->children_count; i++)
            ura_assert(node->children[i]);
        int count = node->children_count;
        bool ok = count == 1 || count == 2;
        char *msg = "'assert' takes a bool, or a bool and a message";
        char *fix = "write it like: assert(n > 0)";
        assert_true(ok, token, msg, fix);
        if (!ok)
            break;
        assert_type(node->children[0], bool_type());
        bool has_msg = count == 2;
        if (has_msg) {
            Node *note = node->children[1];
            bool is_text = note->token->type == STRING_VALUE;
            char *why = "the assert message is a string";
            char *hint = "write it like: assert(n > 0, \"n is 0\")";
            assert_true(is_text, note->token, why, hint);
        }
        break;
    }
    case IF: case ELIF: case ELSE: case LOOP: case FOR: {
        if (kind == FOR)
            ura_assert(node->left);
        bool cond4 = kind != FOR && node->cond;
        if (cond4) {
            ura_assert(node->cond);
            assert_type(node->cond, bool_type());
        }
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++)
            ura_assert(node->children[i]);
        exit_scope();
        if (kind != FOR && node->next)
            ura_assert(node->next);
        break;
    }
    case MATCH: {
        ura_assert(node->left);
        Node *subject = node->left->value_type;
        bool is_known = subject && includes(subject->token->type, INT, ENUM, NULL);
        bool is_spec = subject && subject->token->type == SPEC;
        enter_scope(node);
        for (int i = 0; i < node->children_count; i++) {
            Node *branch = node->children[i];
            bool is_last = i + 1 == node->children_count;
            bool ok = branch->token->type != DEFAULT || is_last;
            char *fix = "move it below the cases";
            char *msg = "'default' must be the last branch";
            assert_true(ok, branch->token, msg, fix);
            for (int j = 0; !is_spec && j < branch->params_count; j++) {
                ura_assert(branch->params[j]);
                if (is_known)
                    assert_type(branch->params[j], subject);
            }
            enter_scope(branch);
            for (int j = 0; j < branch->children_count; j++)
                ura_assert(branch->children[j]);
            exit_scope();
        }
        exit_scope();
        break;
    }
    case CASE: case DEFAULT: {
        if (find_scope(SPEC))
            break;
        Token *at = node->token;
        char *word = "case";
        bool is_default = at->type == DEFAULT;
        if (is_default)
            word = "default";
        char *fix = "put it inside a match, like: match a:";
        assert_error(at, fmt("'%s' without a matching 'match'", word), fix);
        break;
    }
    default: break;
    }
    // clang-format on
}
