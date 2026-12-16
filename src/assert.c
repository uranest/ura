#include "./header.h"

// ASSERTS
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

void assert_fit(Node *literal, Node *type) {
    Token *token = literal->token;
    Token *kind = type->token;
    if (kind->bits > 64)
        return;
    int bits = kind->bits;
    if (!kind->is_uint)
        bits--;
    unsigned long long max = bits == 64 ? ~0ULL : (1ULL << bits) - 1;
    unsigned long long limit = max;
    char *digits = token->num;
    if (digits[0] == '-') {
        digits++;
        limit = kind->is_uint ? 0 : max + 1;
    }
    unsigned long long number = strtoull(digits, NULL, 10);
    if (number <= limit)
        return;
    long long min = kind->is_uint ? 0 : -(long long)max - 1;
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
    else if (!same_type(found, expected))
        assert_error(token, fmt("expected '%T', found '%T'", expected, found), NULL);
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
    } else if (!same_type(ltype, rtype)) {
        char *msg = fmt("can't apply '%s' to '%T' and '%T'", op, ltype, rtype);
        assert_error(token, msg, NULL);
    }
}

void assert_copy(Node *value, Node *type) {
    Token *token = value->token;
    char *msg = "'%T' can't be copied: it has operator clean and no operator =";
    char *fix = "define operator = (left &%T, right &%T), or take it as &%T";
    assert_error(token, fmt(msg, type), fmt(fix, type, type, type));
}

void assert_clean(Node *node) {
    Token *token = node->token;
    if (token->op != CLEAN)
        return;
    bool has_one = node->params_count == 1;
    Node *type = NULL;
    if (has_one)
        type = node->params[0]->data_type;
    bool is_ref = type && type->token->type == REF;
    bool is_struct = is_ref && type->data_type->token->type == STRUCT;
    bool cond0 = is_struct && node->ret_type == NULL;
    if (cond0)
        return;
    char *msg = "'operator clean' takes one &Struct and returns nothing";
    assert_error(token, fmt(msg), "write it like: operator clean (value &Vec):");
}

bool assert_loop(Node *node, Node *in) {
    Node *type = node->right->value_type;
    bool cond0 = in || type == NULL;
    if (cond0)
        return in != NULL;
    Token *token = node->right->token;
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

void assert_enum(Node *node) {
    Token *token = node->token;
    if (node->children_count == 0) {
        char *fix = fmt("add some: enum %s: A, B", token->name);
        assert_error(token, fmt("enum '%s' has no variants", token->name), fix);
    }
    for (int i = 0; i < node->children_count; i++) {
        Token *name = node->children[i]->token;
        Node *value = node->children[i]->left;
        bool cond0 = value && value->token->type == INT && !value->token->is_type;
        char *msg = "the value of '%s' must be an integer";
        bool cond1 = value && !cond0;
        if (cond1)
            assert_error(value->token, fmt(msg, name->name), NULL);
        for (int j = 0; j < i; j++) {
            bool is_same = strcmp2(node->children[j]->token->name, name->name);
            if (is_same)
                assert_error(name, fmt("'%s' is already declared", name->name), NULL);
        }
    }
}

void assert_attrs(Node *node) {
    Token *token = node->token;
    if (node->children_count == 0) {
        char *fix = "add one, like: x i32";
        assert_error(token, fmt("struct '%s' has no attributes", token->name), fix);
    }
    for (int i = 0; i < node->children_count; i++) {
        Token *child = node->children[i]->token;
        bool is_known = includes(child->type, DECLARE, FN_DEC, STRUCT, PUB, NULL);
        char *msg = "a struct holds only attributes and methods";
        if (child->type == ID)
            assert_error(child, fmt("attribute '%s' needs a type", child->name), NULL);
        else if (!is_known)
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
    bool is_value = !includes(token->type, RETURN, BRK, CNT, LOOP, FOR, MATCH, NULL);
    if (is_value)
        return true;
    char *text = fmt("%.*s", after->e - after->s, after->file->buff + after->s);
    return assert_error(after, fmt("expected a value after '%s'", text), NULL);
}

bool assert_target(Node *node) {
    Token *token = node->left->token;
    bool is_target = includes(token->type, ID, DECLARE, DOT, ACCESS, NULL);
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

void assert_unique(Node *node) {
    Token *token = node->token;
    Node *scope = ura.tree;
    if (ura.scopes_count)
        scope = ura.scopes[ura.scopes_count - 1];
    int params = 0;
    if (includes(scope->token->type, FN_DEC, PROTO, NULL))
        params = scope->params_count;
    bool is_var = includes(token->type, DECLARE, PARAM, NULL);
    bool is_fn = includes(token->type, FN_DEC, PROTO, NULL);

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

        Type type = other->token->type;
        bool is_kind = type == token->type;
        is_kind = is_kind || (is_var && includes(type, DECLARE, PARAM, NULL));
        bool is_clash = is_kind && strcmp2(other->token->name, token->name);
        bool cond0 = is_clash && is_fn;
        if (cond0)
            is_clash = same_params(other, node);
        if (!is_clash)
            continue;

        char *msg = "'%s' is already declared, on line %d";
        if (token->type == STRUCT)
            msg = "struct '%s' is already declared, on line %d";
        if (is_fn)
            msg = "'%s' is already defined with these parameters";
        bool cond1 = is_fn && (other->ret_type == NULL) != (node->ret_type == NULL);
        bool cond2 = is_fn && !same_type(other->ret_type, node->ret_type);
        bool cond3 = cond1 || cond2;
        if (cond3)
            msg = "'%s' can't be overloaded on its return type";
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

bool holds_struct(Node *seen, Node *outer, Node *inner) {
    for (int i = 0; i < outer->children_count; i++) {
        Node *attr = outer->children[i];
        Node *type = attr->data_type;
        bool is_attr = attr->token->type == DECLARE;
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

bool assert_struct(Node *node) {
    Token *token = node->token;
    Node *type = node->left->value_type;
    if (type == NULL)
        return false;
    bool is_struct = type->token->type == STRUCT;
    if (is_struct)
        return type->declared != NULL;
    return assert_error(token, fmt("'%T' has no attributes", type), NULL);
}

bool assert_attr(Node *node, Node *attr) {
    Token *name = node->right->token;
    char *owner = node->left->value_type->declared->token->name;
    if (attr)
        return true;
    assert_error(name, fmt("'%s' has no attribute '%s'", owner, name->name), NULL);
    return false;
}

bool assert_receiver(Node *node) {
    Token *token = node->token;
    Node *type = node->children[0]->value_type;
    if (type == NULL)
        return false;
    bool is_ref = type->token->type == REF;
    bool is_struct = is_ref && type->data_type->token->type == STRUCT;
    if (is_struct)
        return type->data_type->declared != NULL;
    return assert_error(token, fmt("'%T' has no methods", type->data_type), NULL);
}

void assert_pub(Node *node) {
    Token *token = node->token;
    Node *scope = NULL;
    if (ura.scopes_count)
        scope = ura.scopes[ura.scopes_count - 1];
    bool is_inside = scope && scope->token->type == STRUCT;
    bool cond0 = !token->is_pub || is_inside;
    if (cond0)
        return;
    char *fix = "move it into a struct, or remove 'pub'";
    char *msg = "'pub' marks a static method; it may only be used inside a struct";
    assert_error(token, msg, fix);
}

bool assert_call(Node *node, Node *scope) {
    Token *token = node->token;
    int self = 0;
    if (token->is_method)
        self = 1;
    Node *fn = node->declared;
    bool is_static = fn && fn->token->is_pub;
    bool is_instance = fn && scope && scope->token->type == STRUCT && !is_static;
    if (is_instance) {
        char *owner = scope->token->name;
        char *fix = "call it on a value, or declare it 'pub fn' to make it static";
        assert_error(token, fmt("'%s::%s' needs a receiver", owner, token->name), fix);
        return false;
    }
    bool cond0 = is_static && token->is_method;
    if (cond0) {
        Node *type = node->children[0]->value_type->data_type;
        char *owner = type->declared->token->name;
        char *fix = fmt("call it with ::, like: %s::%s()", owner, token->name);
        char *msg = fmt("'%s' is a 'pub fn', so it is static", token->name);
        return assert_error(token, msg, fix);
    }
    bool cond1 = node->declared == NULL && token->is_method;
    if (cond1) {
        Node *type = node->children[0]->value_type->data_type;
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
    bool is_varg = node->declared->token->is_varg;
    bool cond3 = is_varg && node->children_count >= expected;
    bool cond4 = cond3 || expected == node->children_count;
    if (cond4)
        return true;
    char *msg = "'%s' expects %d arguments, found %d";
    if (is_varg)
        msg = "'%s' expects at least %d arguments, found %d";
    int found = node->children_count - self;
    return assert_error(token, fmt(msg, token->name, expected - self, found), NULL);
}

void assert_return(Node *node, Node *fn) {
    Token *token = node->token;
    bool has_value = node->left != NULL;
    bool has_type = fn->ret_type != NULL;
    bool cond0 = has_value && !has_type;
    if (cond0)
        assert_error(token, "this function returns nothing", NULL);
    bool cond1 = !has_value && has_type;
    if (cond1)
        assert_error(token, "expected a value after 'return'", NULL);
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

bool assert_address(Node *node) {
    Token *token = node->token;
    Type type = node->left->token->type;
    if (node->left->value_type == NULL)
        return false;
    bool is_written = type == FN_CALL && !token->is_method;
    bool cond0 = !is_written && includes(type, ID, ACCESS, DOT, FN_CALL, NULL);
    if (cond0)
        return true;
    char *fix = "use a variable, an item or an attribute, like: &a or &a[0]";
    return assert_error(token, "can't take the address of this", fix);
}

bool assert_match(Node *node) {
    Node *subject = node->left->value_type;
    bool is_known = subject && includes(subject->token->type, INT, ENUM, NULL);
    bool ok = is_known || subject == NULL;
    if (!ok) {
        Token *token = node->left->token;
        char *fix = "match works on integers and enums";
        assert_error(token, fmt("can't match on '%T'", subject), fix);
    }
    for (int i = 0; i + 1 < node->children_count; i++) {
        Token *token = node->children[i]->token;
        if (token->type != DEFAULT)
            continue;
        char *fix = "move it below the cases";
        assert_error(token, "'default' must be the last branch", fix);
        ok = false;
    }
    return ok;
}

void assert_jump(Node *node) {
    Token *token = node->token;
    if (node->declared)
        return;
    if (token->type == BRK) {
        char *fix = "break only works inside a while or a match";
        assert_error(token, "break outside a loop or match", fix);
    } else {
        char *fix = "continue only works inside a while";
        assert_error(token, "continue outside a loop", fix);
    }
}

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
