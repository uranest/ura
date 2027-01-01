#include "./header.h"

// PACKAGES
//     ura.lock / AGENTS.md     raw bytes, skip the compiler cache
char *read_raw_file(char *path) {
    ioFile in = fopen(path, "rb");
    if (in == NULL)
        return NULL;
    if (fseek(in, 0, SEEK_END) != 0) {
        fclose(in);
        return NULL;
    }
    long size = ftell(in);
    if (size < 0) {
        fclose(in);
        return NULL;
    }
    rewind(in);
    char *buff = arena_alloc(size + 1, sizeof(char));
    if (fread(buff, 1, size, in) != (size_t)size) {
        fclose(in);
        return NULL;
    }
    fclose(in);
    buff[size] = 0;
    return buff;
}

//     dep core 0.0.3 https://github.com/uranest/core fe64c1d
//         name version  url                              commit
//
//     read once  ->  ura.locks     write_lock  ->  ura.lock
void read_lock(char *path) {
    char *at = NULL;
    if (ura.locks_size == 0)
        at = read_raw_file(path);
    if (at == NULL)
        return;
    while (at[0]) {
        int size = strcspn(at, "\n");
        if (size)
            append(ura.locks, fmt("%.*s", size, at));
        at += size;
        if (at[0])
            at++;
    }
}

char *find_lock(char *name) {
    read_lock(fmt("%s/ura.lock", dirname2(ura.paths[0])));
    char *head = fmt("dep %s ", name);
    int size = strlen(head);
    for (int i = 0; i < ura.locks_count; i++) {
        char *line = ura.locks[i];
        if (strncmp2(line, head, size)) {
            char *version = fmt("%.*s", (int)strcspn(line + size, " "), line + size);
            //     dep core     the version is filled in by ura install
            if (version[0] == 0 || strchr(version, '/'))
                return NULL;
            return version;
        }
    }
    return NULL;
}

//     write_lock("core", "dep core 0.0.3 <url> def")
//
//     dep core 0.0.1 <url> abc    ->    dep core 0.0.3 <url> def
//     dep json 1.0.0 <url> 123          dep json 1.0.0 <url> 123
//
//     line == NULL     drop the line     new name     append
void write_lock(char *name, char *line) {
    read_lock("ura.lock");
    char *head = fmt("dep %s", name);
    int head_size = strlen(head);
    char *text = "";
    int count = 0;
    for (int i = 0; i < ura.locks_count; i++) {
        char *kept = ura.locks[i];
        //     dep core ...     new line takes its place, or drops it
        //     dep core         init wrote the name before the version was known
        bool same = strncmp2(kept, head, head_size) && (kept[head_size] == 0 || kept[head_size] == ' ');
        if (same) {
            kept = line;
            line = NULL;
        }
        if (kept == NULL)
            continue;
        ura.locks[count++] = kept;
        text = fmt("%s%s\n", text, kept);
    }
    ura.locks_count = count;
    if (line) {
        append(ura.locks, line);
        text = fmt("%s%s\n", text, line);
    }
    write_file("ura.lock", text);
}

//     shell_line("git rev-parse --short HEAD")   ->   "fe64c1d"
//     stderr / empty                             ->   ""
char *shell_line(char *cmd) {
    ioFile fp = popen(shell_cmd(fmt("%s 2>/dev/null", cmd)), "r");
    char *read = NULL;
    size_t size = 0;
    bool ok = getline(&read, &size, fp) > 0;
    pclose(fp);
    char *line = "";
    if (ok)
        line = fmt("%.*s", (int)strcspn(read, "\r\n"), read);
    free(read);
    return line;
}

//     have 1.4.0   tags 1.4.2 1.9.0 2.0.0   ->  1.9.0
//     have 0.0.2   tags 0.0.5 0.1.0         ->  0.0.5
char *newest_tag(char *dir, char *version) {
    int keep = strcspn(version, ".");
    if (strncmp2(version, "0.", 2))
        keep = 2 + strcspn(version + 2, ".");
    char *pattern = fmt("%.*s.*", keep, version);
    char *cmd = fmt("git -C '%s' tag --list '%s' --sort=-v:refname", dir, pattern);
    return shell_line(cmd);
}

//     0.0.1  0.1.0  0.5.0     digits and dots
bool version_tag(char *tag) {
    if (tag[0] < '0' || tag[0] > '9')
        return false;
    for (int i = 0; tag[i]; i++) {
        if (tag[i] == '.')
            continue;
        if (tag[i] < '0' || tag[i] > '9')
            return false;
    }
    return true;
}

//     0.1.0 newer than 0.0.1
bool version_newer(char *got, char *best) {
    char *a = got;
    char *b = best;
    while (a[0] || b[0]) {
        int na = 0;
        int nb = 0;
        while (a[0] >= '0' && a[0] <= '9')
            na = na * 10 + (*a++ - '0');
        while (b[0] >= '0' && b[0] <= '9')
            nb = nb * 10 + (*b++ - '0');
        if (na != nb)
            return na > nb;
        if (a[0] == '.')
            a++;
        if (b[0] == '.')
            b++;
    }
    return false;
}

//     a quote in the url would break the shell line
bool plain_git_url(char *url) {
    return url && url[0] && strchr(url, '\'') == NULL;
}

//     git ls-remote --tags     newest version tag, or ""
char *latest_remote_tag(char *url) {
    char *best = "";
    if (!plain_git_url(url))
        return best;
    ioFile fp = popen(shell_cmd(fmt("git ls-remote --tags --refs '%s' 2>/dev/null", url)), "r");
    if (fp == NULL)
        return best;
    char *read = NULL;
    size_t size = 0;
    while (getline(&read, &size, fp) > 0) {
        char *tab = strchr(read, '\t');
        if (tab == NULL)
            continue;
        char *ref = tab + 1;
        if (!strncmp2(ref, "refs/tags/", 10))
            continue;
        char *tag = fmt("%.*s", (int)strcspn(ref + 10, "\r\n"), ref + 10);
        if (!version_tag(tag))
            continue;
        if (best[0] == 0 || version_newer(tag, best))
            best = tag;
    }
    free(read);
    pclose(fp);
    return best;
}

//     ref: refs/heads/main     ->  main
char *remote_branch(char *url) {
    if (!plain_git_url(url))
        return "";
    char *line = shell_line(fmt("git ls-remote --symref '%s' HEAD", url));
    if (!strncmp2(line, "ref: refs/heads/", 16))
        return "";
    char *name = fmt("%.*s", (int)strcspn(line + 16, "\t\r\n"), line + 16);
    if (name[0] == 0 || strchr(name, '\''))
        return "";
    return name;
}

//     ura install core
//
//     git clone .../core     ~/.ura/deps/core@<tag>
//     git checkout <tag>     fresh clone + tag exists
//     ura.lock  +=  dep core <tag> <url> <commit>
//     then core/ura.lock
//
//     no version     newest tag on that url, else the default branch
//     folder already there     leave it
//     pin                      write this project's ura.lock
//     nested deps              cache only
void ura_install_ex(char *name, char *url, char *version, bool pin) {
    if (url == NULL)
        url = fmt("https://github.com/uranest/%s", name);
    if (version == NULL) {
        version = latest_remote_tag(url);
        if (version[0] == 0)
            version = remote_branch(url);
        if (version[0] == 0) {
            assert_error_at(NULL, 0, 0, fmt("can't read a version for '%s' from %s", name, url), "ura install <name> <url> <version>");
            return;
        }
    }
    char *deps = fmt("%s/.ura/deps", home2());
    char *dir = fmt("%s/%s@%s", deps, name, version);
    mkdir2(fmt("%s/.ura", home2()));
    mkdir2(deps);

    bool cloned = access(dir, F_OK) != 0;
    bool ok = !cloned;
    //     git clone -q 'url' 'dir'     ' in the url breaks this
    if (cloned)
        ok = system(shell_cmd(fmt("git clone -q '%s' '%s'", url, dir))) == 0;
    if (!ok) {
        char *fix = fmt("check the url: ura install %s <url> [version]", name);
        assert_error_at(NULL, 0, 0, fmt("can't get '%s' from %s", name, url), fix);
        return;
    }

    if (cloned) {
        char *tag = fmt("git -C '%s' rev-parse -q --verify 'refs/tags/%s'", dir, version);
        bool has_tag = system(shell_cmd(fmt("%s >/dev/null", tag))) == 0;
        if (has_tag)
            system(shell_cmd(fmt("git -C '%s' checkout -q '%s'", dir, version)));
    }

    char *commit = shell_line(fmt("git -C '%s' rev-parse --short HEAD", dir));
    if (pin)
        write_lock(name, fmt("dep %s %s %s %s", name, version, url, commit));
    //     ~/.ura/deps/core  ->  core@0.0.1
    symlink2(fmt("%s@%s", name, version), fmt("%s/%s", deps, name));
    ura_install_deps(dir);
    //     core installed json     json already linked itself
    ura_link_pkg_deps(dir);
    if ((ura.flags & URA_COLORS))
        fprint(stdout, "  %s %s %s\n", GREEN("installed"), name, version);
    else
        fprint(stdout, "  installed %s %s\n", name, version);
}

void ura_install(char *name, char *url, char *version) {
    ura_install_ex(name, url, version, true);
}

//     ~/.ura/deps/core@0.0.1     dep core     skip, same package
//     ~/.ura/deps/json@0.0.1     dep core     link
bool ura_dep_is_self(char *pkg_dir, char *dep) {
    char *base = folder_name(pkg_dir);
    int size = strlen(dep);
    if (!strncmp2(base, dep, size))
        return false;
    return base[size] == 0 || base[size] == '@';
}

//     ura.lock
//     dep core 0.0.3 https://... abc
//     ura_pkg_lock_version(..., "core")   ->  "0.0.3"
//     no line                             ->  ""
char *ura_pkg_lock_version(char *pkg_dir, char *dep) {
    char *at = read_raw_file(fmt("%s/ura.lock", pkg_dir));
    if (at == NULL)
        return "";
    while (at[0]) {
        int size = strcspn(at, "\n");
        bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
        if (is_dep) {
            char *words[4];
            lock_words(fmt("%.*s", size - 4, at + 4), words);
            if (strcmp2(words[0], dep))
                return words[1];
        }
        at += size;
        if (at[0])
            at++;
    }
    return "";
}

//     ~/.ura/deps/core  ->  core@0.0.1
//     ura_cache_dep_version("core")  ->  "0.0.1"
//     no link                        ->  ""
char *ura_cache_dep_version(char *dep) {
    char *short_path = fmt("%s/.ura/deps/%s", home2(), dep);
    if (access(short_path, F_OK) != 0)
        return "";
    char *base = folder_name(realpath2(short_path));
    int size = strlen(dep);
    if (strncmp2(base, dep, size) && base[size] == '@' && base[size + 1])
        return base + size + 1;
    return "";
}

//     lock version first
//     no lock     pin ~/.ura/deps/name -> name@version at link time
char *ura_dep_version(char *pkg_dir, char *dep) {
    char *version = ura_pkg_lock_version(pkg_dir, dep);
    if (version[0])
        return version;
    return ura_cache_dep_version(dep);
}

//     ~/.ura/deps/core@0.0.1/@/cstd -> ../../cstd@0.0.1
//     real folder stays     leftover core/cstd link dropped
void ura_link_one_dep(char *pkg_dir, char *dep) {
    if (ura_dep_is_self(pkg_dir, dep))
        return;
    char *version = ura_dep_version(pkg_dir, dep);
    char *versioned = version[0]
        ? fmt("%s/.ura/deps/%s@%s", home2(), dep, version)
        : "";
    bool have_versioned = version[0] && access(versioned, F_OK) == 0;
    char *cached = have_versioned
        ? versioned
        : fmt("%s/.ura/deps/%s", home2(), dep);
    if (access(cached, F_OK) != 0)
        return;

    ura_unlink_symlink(fmt("%s/%s", pkg_dir, dep));

    char *folder = fmt("%s/@", pkg_dir);
    mkdir2(folder);
    char *local = fmt("%s/%s", folder, dep);
    struct stat st;
    bool exists = lstat(local, &st) == 0;
    bool is_dir = exists && S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode);
    if (is_dir)
        return;
    char *target = have_versioned
        ? fmt("../../%s@%s", dep, version)
        : fmt("../../%s", dep);
    symlink2(target, local);
}

void ura_link_uses_in(char *pkg_dir, char *text) {
    char *at = text;
    while (true) {
        char *use = strstr(at, "use \"");
        if (use == NULL)
            break;
        char *path = use + 5;
        char *end = strchr(path, '"');
        if (end == NULL)
            break;
        if (strncmp2(path, "@/", 2)) {
            char *name = path + 2;
            int size = strcspn(name, "/\"");
            if (size)
                ura_link_one_dep(pkg_dir, fmt("%.*s", size, name));
        }
        at = end + 1;
    }
}

void ura_link_pkg_scan(char *pkg_root, char *dir) {
    DIR *d = opendir(dir);
    if (d == NULL)
        return;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        if (entry->d_name[0] == '.' || strcmp2(entry->d_name, "@"))
            continue;
        char *path = fmt("%s/%s", dir, entry->d_name);
        struct stat st;
        if (lstat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode)) {
            ura_link_pkg_scan(pkg_root, path);
            continue;
        }
        int len = strlen(entry->d_name);
        bool is_ura = len > 4 && strcmp2(entry->d_name + len - 4, ".ura");
        if (!is_ura)
            continue;
        ucgFile *file = open_file(path);
        if (file)
            ura_link_uses_in(pkg_root, file->buff);
    }
    closedir(d);
}

bool ura_text_uses_at(char *text, char *dep) {
    char *at = text;
    int size = strlen(dep);
    while (true) {
        char *use = strstr(at, "use \"");
        if (use == NULL)
            return false;
        char *path = use + 5;
        if (strncmp2(path, "@/", 2) && strncmp2(path + 2, dep, size)) {
            char next = path[2 + size];
            if (next == '"' || next == '/')
                return true;
        }
        char *end = strchr(path, '"');
        if (end == NULL)
            return false;
        at = end + 1;
    }
}

bool ura_pkg_uses_at(char *pkg_root, char *dir, char *dep) {
    DIR *d = opendir(dir);
    if (d == NULL)
        return false;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        if (entry->d_name[0] == '.' || strcmp2(entry->d_name, "@"))
            continue;
        char *path = fmt("%s/%s", dir, entry->d_name);
        struct stat st;
        if (lstat(path, &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode) && !S_ISLNK(st.st_mode)) {
            if (ura_pkg_uses_at(pkg_root, path, dep)) {
                closedir(d);
                return true;
            }
            continue;
        }
        int len = strlen(entry->d_name);
        bool is_ura = len > 4 && strcmp2(entry->d_name + len - 4, ".ura");
        if (!is_ura)
            continue;
        char *text = read_raw_file(path);
        if (text && ura_text_uses_at(text, dep)) {
            closedir(d);
            return true;
        }
    }
    closedir(d);
    return false;
}

//     pkg/@/json     gone from ura.lock and from use "@/json"
//     pkg/@/core     still in the lock     keep
void ura_pkg_drop_stale(char *pkg_dir) {
    char *folder = fmt("%s/@", pkg_dir);
    DIR *d = opendir(folder);
    if (d == NULL)
        return;
    for (struct dirent *entry = readdir(d); entry; entry = readdir(d)) {
        if (entry->d_name[0] == '.')
            continue;
        char *dep = entry->d_name;
        if (ura_pkg_lock_version(pkg_dir, dep)[0])
            continue;
        if (ura_pkg_uses_at(pkg_dir, pkg_dir, dep))
            continue;
        ura_unlink_symlink(fmt("%s/%s", folder, dep));
    }
    closedir(d);
}

void ura_link_pkg_deps(char *pkg_dir) {
    char *at = read_raw_file(fmt("%s/ura.lock", pkg_dir));
    if (at != NULL) {
        while (at[0]) {
            int size = strcspn(at, "\n");
            bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
            if (is_dep) {
                char *words[4];
                lock_words(fmt("%.*s", size - 4, at + 4), words);
                ura_link_one_dep(pkg_dir, words[0]);
            }
            at += size;
            if (at[0])
                at++;
        }
    }
    //     no ura.lock     use "@/core" still makes @/core
    ura_link_pkg_scan(pkg_dir, pkg_dir);
    ura_pkg_drop_stale(pkg_dir);
}

//     hello/@/core  ->  ~/.ura/deps/core@0.0.1
//     version from ura.lock next to main.ura
void ura_link_project_deps(char *root) {
    char *lock_path = fmt("%s/ura.lock", root);
    if (access(lock_path, F_OK) != 0)
        return;
    char *at = read_raw_file(lock_path);
    if (at == NULL)
        return;
    char *folder = fmt("%s/@", root);
    mkdir2(folder);
    char *cache = fmt("%s/.ura/deps", home2());
    while (at[0]) {
        int size = strcspn(at, "\n");
        bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
        if (is_dep) {
            char *words[4];
            lock_words(fmt("%.*s", size - 4, at + 4), words);
            char *src = fmt("%s/%s@%s", cache, words[0], words[1]);
            if (access(src, F_OK) != 0)
                src = fmt("%s/%s", cache, words[0]);
            if (access(src, F_OK) == 0)
                symlink2(src, fmt("%s/%s", folder, words[0]));
        }
        at += size;
        if (at[0])
            at++;
    }
}

//     /tmp/json      ->  json
//     /tmp/json/     ->  json
char *folder_name(char *path) {
    int size = strlen(path);
    while (size > 1 && (path[size - 1] == '/' || path[size - 1] == '\\'))
        size--;
    int start = size;
    while (start > 0 && path[start - 1] != '/' && path[start - 1] != '\\')
        start--;
    return fmt("%.*s", size - start, path + start);
}

//     AGENTS.md     tabs stay tabs
bool copy_raw_file(char *src, char *dest) {
    char *buff = read_raw_file(src);
    if (buff == NULL)
        return false;
    write_file(dest, buff);
    return true;
}

//     hello/@/agent/AGENTS.md          use the project link
//     ~/.ura/deps/agent/AGENTS.md      else the cache
char *agent_pkg_dir(char *root) {
    char *local = fmt("%s/@/agent", root);
    if (access(fmt("%s/AGENTS.md", local), F_OK) == 0)
        return local;
    char *cache = fmt("%s/.ura/deps/agent", home2());
    if (access(fmt("%s/AGENTS.md", cache), F_OK) == 0)
        return cache;
    return NULL;
}

//     @/agent/AGENTS.md      ->  hello/AGENTS.md
//     LANGUAGE.md PACKAGES.md CLI.md STYLE.md
void sync_agent_guide(char *root) {
    if (root == NULL || root[0] == 0)
        root = ".";
    char *dir = agent_pkg_dir(root);
    if (dir != NULL) {
        char *files[] = { "AGENTS.md", "LANGUAGE.md", "PACKAGES.md", "CLI.md", "STYLE.md", NULL };
        bool wrote_agents = false;
        for (int i = 0; files[i] != NULL; i++) {
            char *src = fmt("%s/%s", dir, files[i]);
            if (access(src, F_OK) != 0)
                continue;
            if (copy_raw_file(src, fmt("%s/%s", root, files[i])) && strcmp2(files[i], "AGENTS.md"))
                wrote_agents = true;
        }
        if (wrote_agents)
            return;
    }
    write_file(fmt("%s/AGENTS.md", root),
        "# AGENTS\n"
        "\n"
        "Read [uranest/agent](https://github.com/uranest/agent) before writing Ura.\n"
        "After `ura install`, the same guides are in `@/agent`.\n"
    );
}

//     @/agent/AGENTS.md     ura install / ura update refreshes the copies
void sync_agent_guide_here(void) {
    if (access("@/agent/AGENTS.md", F_OK) == 0)
        sync_agent_guide(".");
}

//     ura init --agent [name]
//
//     lock uranest/agent, install it, copy its guides into the project
void prepare_agent(char *root) {
    if (root == NULL || root[0] == 0)
        root = ".";
    char *cwd = getcwd2();
    if (chdir(root) != 0) {
        assert_error_at(NULL, 0, 0, fmt("can't enter '%s'", root), NULL);
        return;
    }
    if (access("ura.lock", F_OK) != 0)
        write_file("ura.lock", "");
    write_lock("agent", "dep agent");
    ura_install("agent", NULL, NULL);
    ura_link_project_deps(".");
    sync_agent_guide(".");
    chdir(cwd);
}

void mkdir_tree(char *path) {
    char *copy = fmt("%s", path);
    for (int i = 1; copy[i]; i++) {
        if (copy[i] != '/' || copy[i - 1] == ':')
            continue;
        copy[i] = 0;
        mkdir2(copy);
        copy[i] = '/';
    }
    mkdir2(copy);
}

void write_tree(char *path, char *text) {
    char *dir = fmt("%s", path);
    int cut = -1;
    for (int i = 0; dir[i]; i++) {
        if (dir[i] == '/')
            cut = i;
    }
    if (cut > 0) {
        dir[cut] = 0;
        mkdir_tree(dir);
    }
    write_file(path, text);
}

//     ura init --backend [name]
//
//     app.ura
//     settings/settings.ura
//     shared/{_.ura,body.ura}     serveUi comes from @/http
//     modules/health/{_.ura,model.ura,service.ura,router.ura}
void ura_init_backend(char *name, int flags) {
    if (name == NULL || name[0] == 0)
        name = ".";
    char *entry_path = fmt("%s/app.ura", name);
    if (access(entry_path, F_OK) == 0) {
        assert_error_at(NULL, 0, 0, fmt("'%s' already exists", entry_path), "pick an empty folder");
        return;
    }
    mkdir2(name);
    write_tree(fmt("%s/settings/settings.ura", name),
        "PORT i32 = 8080\n"
    );
    write_tree(fmt("%s/shared/body.ura", name),
        "type Req = Http::Request\n"
        "type Res = Http::Response\n"
        "\n"
        "fn readDoc(req &Req) Promise<Json>:\n"
        "    doc Json = match req.json():\n"
        "               case fail(e):\n"
        "                   return Promise::fail(e)\n"
        "               case pending():\n"
        "                   return Promise::pending()\n"
        "               case ok(got):\n"
        "                   got\n"
        "    if doc.kind != Json::JsonKind::MAP:\n"
        "        return Promise::fail(\"input wants an object\\n\")\n"
        "    return Promise::ok(doc)\n"
    );
    write_tree(fmt("%s/shared/_.ura", name),
        "use \"./body\"\n"
    );
    write_tree(fmt("%s/modules/health/model.ura", name),
        "struct HealthDTO from Orm::DTO:\n"
        "    status String\n"
        "\n"
        "    fn json() Json:\n"
        "        node Json = Json::object()\n"
        "        node.put(\"status\", Json::text(self.status))\n"
        "        return node\n"
        "\n"
        "operator = (left &HealthDTO, right &HealthDTO):\n"
        "    left.status = right.status\n"
    );
    write_tree(fmt("%s/modules/health/service.ura", name),
        "fn check() HealthDTO:\n"
        "    health HealthDTO\n"
        "    health.status = \"ok\"\n"
        "    return health\n"
    );
    write_tree(fmt("%s/modules/health/router.ura", name),
        "type Req = Http::Request\n"
        "type Res = Http::Response\n"
        "\n"
        "fn routes() Http:\n"
        "    app Http\n"
        "\n"
        "    app.get(\"/api/health\", req &Req) Res:\n"
        "        health HealthDTO = check()\n"
        "        return Res::ok().json(health.json())\n"
        "\n"
        "    app.docGet<HealthDTO>(\"/api/health\")\n"
        "    return app\n"
    );
    write_tree(fmt("%s/modules/health/_.ura", name),
        "use \"./model\"\n"
        "\n"
        "mod health:\n"
        "    use \"./service\"\n"
        "    use \"./router\"\n"
    );
    write_tree(fmt("%s/app.ura", name),
        "use \"@/core\"\n"
        "use \"@/http\"\n"
        "use \"@/json\"\n"
        "use \"@/orm\"\n"
        "\n"
        "use \"./settings/settings\"\n"
        "use \"./shared\"\n"
        "use \"./modules/health\"\n"
        "\n"
        "app Http\n"
        "app = app.mount(health::routes()).fallback(serveUi)\n"
        "\n"
        "match app.listen(PORT):\n"
        "    case fail(e):\n"
        "        io::err(e.chars())\n"
        "        return 1\n"
        "    case pending():\n"
        "        return 1\n"
        "return 0\n"
    );
    write_tree(fmt("%s/tests/_.ura", name),
        "use \"@/core\"\n"
        "use \"@/test\"\n"
        "\n"
        "test::same(\"health\", \"ok\", \"ok\")\n"
        "return test::finish()\n"
    );
    write_tree(fmt("%s/Makefile", name),
        ".PHONY: backend run test clean\n"
        "\n"
        "PORT ?= 8080\n"
        "URL  := http://127.0.0.1:$(PORT)\n"
        "\n"
        "backend:\n"
        "\tura app.ura -o app\n"
        "\n"
        "run: backend\n"
        "\t@echo \"open  $(URL)\"\n"
        "\t@echo \"docs  $(URL)/docs\"\n"
        "\t./app\n"
        "\n"
        "test: backend\n"
        "\tura tests\n"
        "\t./check\n"
        "\n"
        "clean:\n"
        "\trm -f app check\n"
    );
    char *pkg = folder_name(strcmp2(name, ".") ? getcwd2() : name);
    write_tree(fmt("%s/README.md", name), fmt(
        "# %s\n"
        "\n"
        "HTTP backend.\n"
        "\n"
        "```\n"
        "app.ura\n"
        "settings/\n"
        "shared/\n"
        "modules/health/\n"
        "```\n"
        "\n"
        "```\n"
        "ura install\n"
        "make run\n"
        "```\n"
        "\n"
        "`GET /api/health` and `/docs`.\n",
        pkg
    ));
    write_tree(fmt("%s/.gitignore", name), "@/\napp\ncheck\n*.ll\n*.o\n");

    char *cwd = getcwd2();
    if (chdir(name) != 0) {
        assert_error_at(NULL, 0, 0, fmt("can't enter '%s'", name), NULL);
        return;
    }
    write_lock("core", "dep core");
    write_lock("http", "dep http");
    write_lock("json", "dep json");
    write_lock("orm", "dep orm");
    write_lock("test", "dep test");
    chdir(cwd);
    if (flags & INIT_AGENT)
        prepare_agent(name);

    char *folder = strcmp2(name, ".") ? "." : name;
    char *enter = "";
    if (!strcmp2(name, "."))
        enter = fmt("  cd %-26s enter the project\n", name);
    phelp(fmt(
        "backend ready\n"
        "  %s/                          app.ura + modules/health\n"
        "\n"
        "next\n"
        "%s"
        "  ura install                   get packages, link ./@/\n"
        "  ura app.ura -o app            compile the server\n"
        "  ./app                         listen on 8080\n"
        "  /api/health                   health route\n"
        "  /docs                         route docs\n",
        folder,
        enter
    ));
}

//     ura init [name]            main.ura  tests/_.ura  ura.lock (core, test)
//     ura init --dep [name]      _.ura     tests/_.ura  ura.lock (empty)
//     ura init --backend [name]  app.ura + modules/health
//     ura init --agent [name]    copy agent guides; existing project: refresh
//
//     entry already there     stop     --agent     refresh
void ura_init(char *name, int flags) {
    if (flags & INIT_BACKEND) {
        if (flags & INIT_DEP) {
            assert_error_at(NULL, 0, 0, "use --backend or --dep", "pick one project kind");
            return;
        }
        ura_init_backend(name, flags);
        return;
    }
    if (name == NULL || name[0] == 0)
        name = ".";
    char *entry = (flags & INIT_DEP) ? "_.ura" : "main.ura";
    char *entry_path = fmt("%s/%s", name, entry);
    char *tests_path = fmt("%s/tests/_.ura", name);
    bool has_entry = access(entry_path, F_OK) == 0;
    bool has_lib = access(fmt("%s/_.ura", name), F_OK) == 0;
    bool has_app = access(fmt("%s/main.ura", name), F_OK) == 0;
    bool has_tests = access(tests_path, F_OK) == 0;
    if ((flags & INIT_AGENT) && (has_lib || has_app)) {
        prepare_agent(name);
        phelp(fmt(
            "agent ready\n"
            "  %s/AGENTS.md                   copied from uranest/agent\n"
            "  LANGUAGE.md PACKAGES.md        the rest of those guides\n"
            "  CLI.md STYLE.md\n"
            "\n"
            "next\n"
            "  read AGENTS.md                 language rules for the agent\n"
            "  ura install                    refresh the guides with the package\n",
            strcmp2(name, ".") ? "." : name
        ));
        return;
    }
    if (has_entry) {
        assert_error_at(NULL, 0, 0, fmt("'%s' already exists", entry_path), "pick an empty folder");
        return;
    }
    mkdir2(name);
    mkdir2(fmt("%s/tests", name));
    if (!has_tests) {
        write_file(tests_path,
            "use \"@/core\"\n"
            "use \"@/test\"\n"
            "\n"
            "test::same(\"hello\", \"ura\", \"ura\")\n"
            "return test::finish()\n"
        );
    }

    if (flags & INIT_DEP) {
        char *pkg = folder_name(strcmp2(name, ".") ? getcwd2() : name);
        write_file(entry_path, fmt("// %s\n", pkg));
        write_file(fmt("%s/README.md", name), fmt(
            "# %s\n"
            "\n"
            "```ura\n"
            "use \"@/%s\"\n"
            "```\n",
            pkg, pkg
        ));
        write_file(fmt("%s/.gitignore", name), "@/\ncheck\n");
        write_file(fmt("%s/ura.lock", name), "");
        if (flags & INIT_AGENT)
            prepare_agent(name);

        char *folder = strcmp2(name, ".") ? "." : name;
        char *enter = "";
        if (!strcmp2(name, "."))
            enter = fmt("  cd %-26s enter the library\n", name);
        phelp(fmt(
            "library ready\n"
            "  %s/                          _.ura + tests/_.ura + ura.lock\n"
            "\n"
            "next\n"
            "%s"
            "  ura install core              add a package when you need one\n"
            "  ura install test              checks for ura tests\n"
            "  ura tests                     compile tests/_.ura\n"
            "  use \"@/%s\"                    load this library\n",
            folder,
            enter,
            pkg
        ));
        return;
    }

    char *main_path = entry_path;
    //     hello from Amestris     String Array for Maybe $"..." io::
    char *sample =
        "use \"@/core\"\n"
        "\n"
        "fn alchemist() String:\n"
        "    key String = \"USER\"\n"
        "    @if os(\"windows\"):\n"
        "        key = \"USERNAME\"\n"
        "    @end\n"
        "    who String = env::get(key) ? \"stranger\"\n"
        "    return who\n"
        "\n"
        "fn main() i32:\n"
        "    who String = alchemist()\n"
        "    sins Array<String> = [\"Lust\", \"Gluttony\", \"Envy\", \"Greed\", \"Wrath\", \"Sloth\", \"Pride\"]\n"
        "\n"
        "    io::out($\"hello, {io::cyan}{who}{io::reset}\\n\")\n"
        "    io::out($\"{io::dim}equivalent exchange: a road through Amestris.{io::reset}\\n\")\n"
        "    io::out($\"\\n{io::bold}{io::mag}the Homunculi:{io::reset}\\n\")\n"
        "    for name in sins:\n"
        "        io::out($\"  {io::dim}·{io::reset} {io::yellow}{name}{io::reset}\\n\")\n"
        "\n"
        "    n i32 = Maybe<i32>::some(sins.size) ? 0\n"
        "    io::out($\"\\n{io::green}{n}{io::reset} names wait beyond the Gate.\\n\")\n"
        "    return 0\n";
    write_file(main_path, sample);

    char *readme = fmt(
        "# %s\n"
        "\n"
        "A small transmutation — `Array`, `for`, `Maybe`, `$\"...\"`, `io::` colors.\n"
        "\n"
        "```\n"
        "ura install\n"
        "ura main.ura\n"
        "./main\n"
        "```\n",
        strcmp2(name, ".") ? "ura" : name
    );
    write_file(fmt("%s/README.md", name), readme);
    write_file(fmt("%s/.gitignore", name), "@/\nmain\ncheck\n*.ll\n*.o\n");

    char *cwd = getcwd2();
    if (chdir(name) != 0) {
        assert_error_at(NULL, 0, 0, fmt("can't enter '%s'", name), NULL);
        return;
    }
    //     ura.lock     dep core
    //     ura install  reads the newest tag and fills the version
    write_lock("core", "dep core");
    write_lock("test", "dep test");
    chdir(cwd);
    if (flags & INIT_AGENT)
        prepare_agent(name);

    char *folder = strcmp2(name, ".") ? "." : name;
    char *enter = "";
    if (!strcmp2(name, "."))
        enter = fmt("  cd %-26s enter the project\n", name);
    phelp(fmt(
        "project ready\n"
        "  %s/                          main.ura + tests/_.ura + ura.lock\n"
        "\n"
        "next\n"
        "%s"
        "  ura install                   get packages, link ./@/\n"
        "  ura init --agent              add AI guides when an agent writes the code\n"
        "  ura main.ura                  makes ./main from main.ura\n"
        "  ura tests                     compile tests/_.ura to ./check\n"
        "  ./main                        run it\n",
        folder,
        enter
    ));
}

//     core 0.0.1 https://... abc
//     words  [0]  [1]   [2]      [3]
//     missing field              ""
void lock_words(char *line, char *words[4]) {
    words[0] = words[1] = words[2] = words[3] = "";
    for (int k = 0; k < 4 && line[0]; k++) {
        int size = strcspn(line, " ");
        words[k] = fmt("%.*s", size, line);
        line += size;
        if (line[0] == ' ')
            line++;
    }
}

//     core/ura.lock     fetched, not copied onto the app lock
//     parsed            this process already walked it
void ura_install_deps(char *dir) {
    ucgFile *lock = open_file(fmt("%s/ura.lock", dir));
    if (lock == NULL || (lock->flags & FILE_PARSED))
        return;
    lock->flags |= FILE_PARSED;
    char *at = lock->buff;
    while (at[0]) {
        int size = strcspn(at, "\n");
        bool is_dep = size > 4 && strncmp2(at, "dep ", 4);
        if (is_dep) {
            char *words[4];
            lock_words(fmt("%.*s", size - 4, at + 4), words);
            ura_install_ex(words[0], words[2][0] ? words[2] : NULL, words[1][0] ? words[1] : NULL, false);
        }
        at += size;
        if (at[0])
            at++;
    }
}

//     ura install                         every package in ura.lock
//     ura install core [url] [version]    clone, add lock line
//     ura remove core                     drop lock line, folder stays
//     ura list                            print ura.lock
//     ura update [core]                   newest safe tag, install
void ura_deps(char *cmd, char **args, int count) {
    char *name = NULL;
    char *url = NULL;
    char *version = NULL;
    // clang-format off
    if (count > 0) name = args[0];
    if (count > 1) url = args[1];
    if (count > 2) version = args[2];
    // clang-format on
    int flags = 0;
    if (strcmp2(cmd, "install"))
        flags |= DEP_INSTALL;
    if (strcmp2(cmd, "update"))
        flags |= DEP_UPDATE;
    if (strcmp2(cmd, "list"))
        flags |= DEP_LIST;
    if (strcmp2(cmd, "remove"))
        flags |= DEP_REMOVE;

    //     ura install     every line of ura.lock here
    if ((flags & DEP_INSTALL) && name == NULL) {
        if (access("ura.lock", F_OK) != 0) {
            assert_error_at(NULL, 0, 0, "no ura.lock here", "ura init   or   ura install core");
            return;
        }
        read_lock("ura.lock");
        if (ura.locks_count == 0) {
            phelp(
                "no packages\n"
                "\n"
                "next\n"
                "  ura install core              add a package\n"
            );
            return;
        }
        phelp("packages\n");
        for (int i = 0; i < ura.locks_count; i++) {
            char *line = ura.locks[i] + strlen("dep ");
            char *words[4];
            lock_words(line, words);
            ura_install_ex(words[0], words[2][0] ? words[2] : NULL, words[1][0] ? words[1] : NULL, true);
        }
        ura_link_project_deps(".");
        sync_agent_guide_here();
        if (access("main.ura", F_OK) == 0)
            phelp(
                "\n"
                "next\n"
                "  ura main.ura                  makes ./main from main.ura\n"
                "  ./main                        run it\n"
            );
        else if (access("app.ura", F_OK) == 0)
            phelp(
                "\n"
                "next\n"
                "  ura app.ura -o app            compile the server\n"
                "  ./app                         listen on 8080\n"
            );
        else if (access("backend/app.ura", F_OK) == 0)
            phelp(
                "\n"
                "next\n"
                "  ura backend/app.ura -o app    compile the server\n"
                "  ./app                         listen on 8080\n"
            );
        else
            phelp(fmt(
                "\n"
                "next\n"
                "  use \"@/%s\"                    load this library\n",
                folder_name(getcwd2())
            ));
        return;
    }
    if ((flags & DEP_REMOVE) && name == NULL) {
        assert_error_at(NULL, 0, 0, "expected a name", "ura remove core");
        return;
    }
    if (flags & DEP_INSTALL) {
        ura_install(name, url, version);
        ura_link_project_deps(".");
        sync_agent_guide_here();
        return;
    }
    if (flags & DEP_REMOVE) {
        write_lock(name, NULL);
        //     @/core  ->  ~/.ura/deps/core@0.0.1     unlink
        //     @/core/   real folder                  leave it
        ura_unlink_symlink(fmt("@/%s", name));
        fprint(stdout, "removed %s\n", name);
        return;
    }

    read_lock("ura.lock");
    for (int i = 0; i < ura.locks_count; i++) {
        char *line = ura.locks[i] + strlen("dep ");
        if (flags & DEP_LIST) {
            fprint(stdout, "%s\n", line);
            continue;
        }
        char *words[4];
        lock_words(line, words);
        bool is_other = name && !strcmp2(name, words[0]);
        if (is_other)
            continue;
        char *dir = fmt("%s/.ura/deps/%s@%s", home2(), words[0], words[1]);
        system(shell_cmd(fmt("git -C '%s' fetch -q --tags 2>/dev/null", dir)));
        char *tag = newest_tag(dir, words[1]);
        bool is_newer = tag[0] && !strcmp2(tag, words[1]);
        if (!is_newer) {
            fprint(stdout, "%s %s is up to date\n", words[0], words[1]);
            continue;
        }
        ura_install(words[0], words[2], tag);
    }
    if (flags & DEP_UPDATE) {
        ura_link_project_deps(".");
        sync_agent_guide_here();
    }
}

//     ura upgrade     latest GitHub release replaces this binary
void ura_upgrade(void) {
    char *self = ura_self_path();
    if (self == NULL) {
        assert_error_at(NULL, 0, 0, "can't find this ura binary", "ura -version");
        return;
    }

    char *url = getenv("URA_RELEASE_URL");
    if (url == NULL || url[0] == 0)
        url = fmt("https://github.com/uranest/ura/releases/latest/download/%s", ura_release_asset());

    char *tmp = fmt("%s.upgrade%s", self, EXE_EXTENSION);
    fprint(stdout, "downloading %s\n", url);
    if (system(shell_cmd(fmt("curl -fsSL -o '%s' '%s'", tmp, url))) != 0) {
        remove(tmp);
        assert_error_at(NULL, 0, 0, "can't download the latest ura", "curl -fsSL https://uranest.github.io/website/install.sh | sh");
        return;
    }
    chmod(tmp, 0755);
    if (system(shell_cmd(fmt("'%s' -version", tmp))) != 0) {
        char *prefix = dirname2(dirname2(self));
        remove(tmp);
        fprint(stdout, "release binary did not run, falling back to the website installer\n");
        if (system(installer_command(prefix)) != 0) {
            assert_error_at(NULL, 0, 0, "can't upgrade ura", "curl -fsSL https://uranest.github.io/website/install.sh | sh");
            return;
        }
        return;
    }

    if (!replace_file(tmp, self)) {
        assert_error_at(NULL, 0, 0, fmt("can't replace %s", self), "check write permission on that path");
        return;
    }

    fprint(stdout, "upgraded %s\n", self);
    system(shell_cmd(fmt("'%s' -version", self)));
}

//     hello/src/main.ura     use "@/core"
//     hello/src/@/core/_.ura
//     hello/@/core/_.ura     walk up until found
char *ura_find_at(char *from, char *folder) {
    char *dir = from;
    while (true) {
        char *path = fmt("%s/@/%s/_.ura", dir, folder);
        if (access(path, F_OK) == 0)
            return path;
        path = fmt("%s/@/%s.ura", dir, folder);
        if (access(path, F_OK) == 0)
            return path;
        char *up = dirname2(dir);
        if (strcmp2(up, dir))
            return NULL;
        dir = up;
    }
}

bool ura_use_path(char *name) {
    ucgFile *prev = ura.file;
    int line = ura.line;
    int space = ura.space;
    int first = ura.tokens_count;
    char *path = fmt("%s/%s.ura", dirname2(prev->path), name);
    if (access(path, F_OK) != 0)
        path = fmt("%s/%s/_.ura", dirname2(prev->path), name);
    if (strncmp2(name, "@/", 2)) {
        char *folder = name + 2;
        char *local = ura_find_at(dirname2(prev->path), folder);
        if (local)
            path = local;
        else {
            char *version = find_lock(folder);
            if (version)
                folder = fmt("%s@%s", name + 2, version);
            path = fmt("%s/.ura/deps/%s/_.ura", home2(), folder);
            if (access(path, F_OK) != 0)
                path = fmt("%s/.ura/deps/%s/%s.ura", home2(), folder, name + 2);
        }
    }
    ura.last_use_path = path;
    bool ok = ura_use_file(path);
    for (int i = first; i < ura.tokens_count; i++)
        ura.tokens[i]->space += space;
    ura.file = prev;
    ura.line = line;
    ura.space = space;
    return ok;
}
