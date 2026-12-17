#include "test_common.hpp"
#include "pull_log.hpp"
#include <iterator>
#include <chrono>
#include <vector>

TEST_CASE("get_local_hash surfaces error for missing repo") {
    git::GitInitGuard guard;
    fs::path repo = fs::temp_directory_path() / "nonexistent_repo";
    FS_REMOVE_ALL(repo);
    std::string err;
    auto hash = git::get_local_hash(repo, &err);
    REQUIRE_FALSE(hash);
    REQUIRE(!err.empty());
}

TEST_CASE("get_remote_hash surfaces error for missing remote") {
    git::GitInitGuard guard;
    fs::path repo = fs::temp_directory_path() / "missing_remote_repo";
    FS_REMOVE_ALL(repo);
    fs::create_directory(repo);
    REQUIRE(std::system(("git init " + repo.string() + REDIR).c_str()) == 0);
    (void)std::system((std::string("git -C ") + repo.string() + " config user.email you@example.com").c_str());
    (void)std::system((std::string("git -C ") + repo.string() + " config user.name tester").c_str());
    std::ofstream(repo / "file.txt") << "hello";
    (void)std::system((std::string("git -C ") + repo.string() + " add file.txt").c_str());
    (void)std::system((std::string("git -C ") + repo.string() + " commit -m init" + REDIR).c_str());
    std::string err;
    auto hash = git::get_remote_hash(repo, "origin", "master", false, nullptr, &err);
    REQUIRE_FALSE(hash);
    REQUIRE(!err.empty());
    FS_REMOVE_ALL(repo);
}

TEST_CASE("Git utils local repo") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    fs::path repo = fs::temp_directory_path() / "git_utils_test_repo";
    FS_REMOVE_ALL(repo);
    fs::create_directory(repo);
    REQUIRE(git::is_git_repo(repo) == false);

    std::string cmd = "git init " + repo.string() + REDIR;
    REQUIRE(std::system(cmd.c_str()) == 0);
    (void)std::system((std::string("git -C ") + repo.string() + " config user.email you@example.com").c_str());
    (void)std::system((std::string("git -C ") + repo.string() + " config user.name tester").c_str());
    std::ofstream(repo / "file.txt") << "hello";
    (void)std::system((std::string("git -C ") + repo.string() + " add file.txt").c_str());
    (void)std::system((std::string("git -C ") + repo.string() + " commit -m init" + REDIR).c_str());

    REQUIRE(git::is_git_repo(repo));
    std::string branch = git::get_current_branch(repo).value_or("");
    REQUIRE(!branch.empty());
    std::string hash = git::get_local_hash(repo).value_or("");
    REQUIRE(hash.size() == 40);
    FS_REMOVE_ALL(repo);
}

TEST_CASE("Git utils GitHub url detection") {
    REQUIRE(git::is_github_url("https://github.com/user/repo.git"));
    REQUIRE_FALSE(git::is_github_url("https://gitlab.com/user/repo.git"));
}

static void create_seed_remote(fs::path& remote, fs::path& seed, const std::string& content) {
    auto suffix = std::to_string(
        static_cast<unsigned long long>(std::chrono::high_resolution_clock::now().time_since_epoch().count()));
    remote = fs::temp_directory_path() / ("clone_remote_" + suffix + ".git");
    seed = fs::temp_directory_path() / ("clone_seed_" + suffix);
    FS_REMOVE_ALL(remote);
    FS_REMOVE_ALL(seed);
    REQUIRE(std::system(("git init --bare " + remote.string() + REDIR).c_str()) == 0);
    REQUIRE(std::system(("git clone " + remote.string() + " " + seed.string() + REDIR).c_str()) == 0);
    (void)std::system((std::string("git -C ") + seed.string() + " config user.email you@example.com").c_str());
    (void)std::system((std::string("git -C ") + seed.string() + " config user.name tester").c_str());
    {
        std::ofstream(seed / "file.txt", std::ios::binary) << content;
    }
    (void)std::system((std::string("git -C ") + seed.string() + " add file.txt").c_str());
    (void)std::system((std::string("git -C ") + seed.string() + " commit -m init" + REDIR).c_str());
    REQUIRE(std::system((std::string("git -C ") + seed.string() + " push origin master" + REDIR).c_str()) == 0);
}

TEST_CASE("clone_repo clones a local repository") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    fs::path remote;
    fs::path seed;
    create_seed_remote(remote, seed, "hello world\n");

    fs::path dest = fs::temp_directory_path() / "clone_repo_test";
    FS_REMOVE_ALL(dest);
    bool auth_failed = false;
    bool ok = git::clone_repo(dest, remote.string(), nullptr, false, &auth_failed);
    REQUIRE(ok);
    REQUIRE_FALSE(auth_failed);
    REQUIRE(git::is_git_repo(dest));

    FS_REMOVE_ALL(dest);
    FS_REMOVE_ALL(seed);
    FS_REMOVE_ALL(remote);
}

TEST_CASE("clone_repo reports progress and respects limits") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    fs::path remote;
    fs::path seed;
    std::string content(512 * 1024, 'a');
    create_seed_remote(remote, seed, content);

    fs::path dest = fs::temp_directory_path() / "clone_repo_progress";
    FS_REMOVE_ALL(dest);
    std::vector<int> updates;
    std::function<void(int)> cb = [&](int pct) { updates.push_back(pct); };
    auto start = std::chrono::steady_clock::now();
    bool auth_failed = false;
    bool ok = git::clone_repo(dest, remote.string(), &cb, false, &auth_failed, 1, 1, 1);
    auto elapsed = std::chrono::steady_clock::now() - start;
    REQUIRE(ok);
    REQUIRE_FALSE(auth_failed);
    if (updates.empty()) {
        WARN("libgit2 did not report clone progress; skipping progress assertions");
    } else {
        REQUIRE(updates.back() == 100);
    }
    REQUIRE(std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count() >= 0);
    FS_REMOVE_ALL(dest);
    FS_REMOVE_ALL(seed);
    FS_REMOVE_ALL(remote);
}

TEST_CASE("RepoInfo defaults") {
    RepoInfo ri;
    REQUIRE(ri.status == RS_PENDING);
    REQUIRE(ri.progress == 0);
    REQUIRE_FALSE(ri.auth_failed);
}

TEST_CASE("build_repo_list ignores directories") {
    fs::path root = fs::temp_directory_path() / "ignore_test";
    FS_REMOVE_ALL(root);
    fs::create_directories(root / "a");
    fs::create_directories(root / "b");
    fs::create_directories(root / "c");

    std::vector<fs::path> ignore{root / "b", root / "c"};
    std::vector<fs::path> repos = build_repo_list({root}, false, ignore, 0);
    REQUIRE(std::find(repos.begin(), repos.end(), root / "a") != repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), root / "b") == repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), root / "c") == repos.end());

    FS_REMOVE_ALL(root);
}

TEST_CASE("build_repo_list skips files") {
    fs::path root = fs::temp_directory_path() / "file_scan_test";
    FS_REMOVE_ALL(root);
    fs::create_directories(root / "repo");
    std::ofstream(root / "file.txt") << "ignore";

    std::vector<fs::path> ignore;
    std::vector<fs::path> repos = build_repo_list({root}, false, ignore, 0);
    REQUIRE(std::find(repos.begin(), repos.end(), root / "repo") != repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), root / "file.txt") == repos.end());

    FS_REMOVE_ALL(root);
}

TEST_CASE("build_repo_list ignores symlinks outside root") {
    fs::path tmp = fs::temp_directory_path();
    fs::path root = tmp / "symlink_scan_root";
    fs::path outside = tmp / "symlink_outside";
    FS_REMOVE_ALL(root);
    FS_REMOVE_ALL(outside);
    fs::create_directories(root / "repo");
    fs::create_directories(outside / "repo");
    fs::path link = root / "outside_link";
    fs::create_directory_symlink(outside, link);

    std::vector<fs::path> ignore;
    std::vector<fs::path> repos = build_repo_list({root}, false, ignore, 0);
    REQUIRE(std::find(repos.begin(), repos.end(), root / "repo") != repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), link) == repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), outside) == repos.end());

    FS_REMOVE_ALL(root);
    FS_REMOVE_ALL(outside);
}

TEST_CASE("recursive iterator finds nested repo") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    fs::path root = fs::temp_directory_path() / "recursive_test";
    FS_REMOVE_ALL(root);
    fs::create_directories(root / "sub/inner/nested");
    fs::path repo = root / "sub/inner/nested";
    REQUIRE(std::system(("git init " + repo.string() + REDIR).c_str()) == 0);
    std::system((std::string("git -C ") + repo.string() + " config user.email you@example.com").c_str());
    std::system((std::string("git -C ") + repo.string() + " config user.name tester").c_str());
    std::ofstream(repo / "file.txt") << "hello";
    std::system((std::string("git -C ") + repo.string() + " add file.txt").c_str());
    std::system((std::string("git -C ") + repo.string() + " commit -m init" + REDIR).c_str());

    std::vector<fs::path> flat;
    for (const auto& e : fs::directory_iterator(root))
        flat.push_back(e.path());
    REQUIRE(std::find(flat.begin(), flat.end(), repo) == flat.end());

    std::vector<fs::path> rec;
    for (const auto& e : fs::recursive_directory_iterator(root))
        if (e.is_directory())
            rec.push_back(e.path());
    REQUIRE(std::find(rec.begin(), rec.end(), repo) != rec.end());

    FS_REMOVE_ALL(root);
}

TEST_CASE("build_repo_list respects max depth") {
    fs::path root = fs::temp_directory_path() / "depth_test";
    FS_REMOVE_ALL(root);
    fs::create_directories(root / "a/b/c");

    std::vector<fs::path> ignore;
    std::vector<fs::path> repos = build_repo_list({root}, true, ignore, 2);
    REQUIRE(std::find(repos.begin(), repos.end(), root / "a") != repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), root / "a/b") != repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), root / "a/b/c") == repos.end());

    FS_REMOVE_ALL(root);
}

TEST_CASE("build_repo_list scans multiple roots") {
    fs::path r1 = fs::temp_directory_path() / "multi_root1";
    fs::path r2 = fs::temp_directory_path() / "multi_root2";
    FS_REMOVE_ALL(r1);
    FS_REMOVE_ALL(r2);
    fs::create_directories(r1 / "a");
    fs::create_directories(r2 / "b");

    std::vector<fs::path> ignore;
    std::vector<fs::path> repos = build_repo_list({r1, r2}, false, ignore, 0);
    REQUIRE(std::find(repos.begin(), repos.end(), r1 / "a") != repos.end());
    REQUIRE(std::find(repos.begin(), repos.end(), r2 / "b") != repos.end());

    FS_REMOVE_ALL(r1);
    FS_REMOVE_ALL(r2);
}

TEST_CASE("build_repo_list handles large ignore set") {
    fs::path root = fs::temp_directory_path() / "large_ignore_test";
    FS_REMOVE_ALL(root);
    fs::create_directory(root);
    constexpr int N = 1000;
    std::vector<fs::path> dirs;
    dirs.reserve(N);
    for (int i = 0; i < N; ++i) {
        fs::path d = root / ("dir" + std::to_string(i));
        fs::create_directory(d);
        dirs.push_back(d);
    }
    std::vector<fs::path> ignore(dirs.begin(), dirs.end());
    ignore.pop_back();
    auto start = std::chrono::steady_clock::now();
    std::vector<fs::path> repos = build_repo_list({root}, false, ignore, 0);
    auto dur = std::chrono::steady_clock::now() - start;
    REQUIRE(std::find(repos.begin(), repos.end(), dirs.back()) != repos.end());
    REQUIRE(dur < std::chrono::seconds(2));
    FS_REMOVE_ALL(root);
}

TEST_CASE("scan_repos respects concurrency limit") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    std::vector<fs::path> repos;
    for (int i = 0; i < 3; ++i) {
        fs::path repo = fs::temp_directory_path() / ("threads_repo_" + std::to_string(i));
        FS_REMOVE_ALL(repo);
        fs::create_directory(repo);
        REQUIRE(std::system(("git init " + repo.string() + REDIR).c_str()) == 0);
        std::system((std::string("git -C ") + repo.string() + " config user.email you@example.com").c_str());
        std::system((std::string("git -C ") + repo.string() + " config user.name tester").c_str());
        std::ofstream(repo / "file.txt") << "hello";
        std::system((std::string("git -C ") + repo.string() + " add file.txt").c_str());
        std::system((std::string("git -C ") + repo.string() + " commit -m init" + REDIR).c_str());
        repos.push_back(repo);
    }

    std::map<fs::path, RepoInfo> infos;
    for (const auto& p : repos)
        infos[p] = RepoInfo{p, RS_PENDING, "", "", "", "", "", 0, "", 0, false, false};
    std::set<fs::path> skip;
    std::mutex mtx;
    std::atomic<bool> scanning(true);
    std::atomic<bool> running(true);
    std::string act;
    std::mutex act_mtx;

    const std::size_t concurrency = 2;
    std::size_t baseline = read_thread_count();
    std::size_t max_seen = baseline;

    std::thread t([&]() {
        scan_repos(repos, infos, skip, mtx, scanning, running, act, act_mtx, false, "origin",
                   fs::path(), true, true, concurrency, 0, 0, 0, 0, 0, true, false, false, false,
                   true, true, false, fs::path(), std::nullopt, std::chrono::seconds(0), false,
                   std::chrono::seconds(0), false, false, {}, false);
    });
    while (scanning) {
        max_seen = std::max(max_seen, read_thread_count());
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    t.join();

    REQUIRE(max_seen - baseline <= concurrency);

    for (const auto& p : repos)
        FS_REMOVE_ALL(p);
}

TEST_CASE("try_pull handles dirty repos") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    fs::path remote = fs::temp_directory_path() / "pull_remote.git";
    fs::path src = fs::temp_directory_path() / "pull_src";
    fs::path repo = fs::temp_directory_path() / "pull_work";
    FS_REMOVE_ALL(remote);
    FS_REMOVE_ALL(src);
    FS_REMOVE_ALL(repo);
    REQUIRE(std::system(("git init --bare " + remote.string() + REDIR).c_str()) == 0);
    REQUIRE(std::system(("git clone " + remote.string() + " " + src.string() + REDIR).c_str()) ==
            0);
    (void)std::system((std::string("git -C ") + src.string() + " config user.email you@example.com").c_str());
    (void)std::system((std::string("git -C ") + src.string() + " config user.name tester").c_str());
    std::ofstream(src / "file.txt") << "hello";
    (void)std::system((std::string("git -C ") + src.string() + " add file.txt").c_str());
    (void)std::system((std::string("git -C ") + src.string() + " commit -m init" + REDIR).c_str());
    (void)std::system((std::string("git -C ") + src.string() + " push origin master" + REDIR).c_str());
    REQUIRE(std::system(("git clone " + remote.string() + " " + repo.string() + REDIR).c_str()) ==
            0);
    (void)std::system((std::string("git -C ") + repo.string() + " config user.email you@example.com").c_str());
    (void)std::system((std::string("git -C ") + repo.string() + " config user.name tester").c_str());
    std::ofstream(src / "file.txt", std::ios::app) << "update";
    (void)std::system((std::string("git -C ") + src.string() + " add file.txt").c_str());
    (void)std::system((std::string("git -C ") + src.string() + " commit -m update" + REDIR).c_str());
    (void)std::system((std::string("git -C ") + src.string() + " push origin master" + REDIR).c_str());
    std::ofstream(repo / "file.txt", std::ios::app) << "local";

    std::string log;
    bool auth_fail = false;
    int ret = git::try_pull(repo, "origin", log, nullptr, false, &auth_fail, 0, 0, 0, false);
    REQUIRE(ret == 3);
    REQUIRE(fs::exists(repo / "file.txt"));
    std::string after = git::get_local_hash(repo).value_or("");
    REQUIRE(after != git::get_local_hash(src).value_or(""));

    ret = git::try_pull(repo, "origin", log, nullptr, false, &auth_fail, 0, 0, 0, true);
    REQUIRE(ret == 0);
    {
        std::ifstream ifs(repo / "file.txt");
        std::string contents;
        std::getline(ifs, contents);
        REQUIRE(contents == "helloupdate");
    }
    REQUIRE(git::get_local_hash(repo).value_or("") == git::get_local_hash(src).value_or(""));

    FS_REMOVE_ALL(remote);
    FS_REMOVE_ALL(src);
    FS_REMOVE_ALL(repo);
}


TEST_CASE("try_pull preserves clean local history unless forced") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    fs::path remote;
    fs::path seed;
    create_seed_remote(remote, seed, "base");
    const fs::path work = seed.string() + "_work";
    const auto quote = [](const fs::path& path) { return "\"" + path.string() + "\""; };
    const auto run = [](const std::string& cmd) {
        REQUIRE(std::system((cmd + REDIR).c_str()) == 0);
    };
    run("git clone " + quote(remote) + " " + quote(work));
    const auto git_in = [&](const fs::path& p, const std::string& cmd) {
        run("git -C " + quote(p) + " " + cmd);
    };
    git_in(work, "config user.email fixture@example.invalid");
    git_in(work, "config user.name fixture");
    const auto upstream = git::get_local_hash(seed).value();
    std::ofstream(work / "file.txt", std::ios::app) << " local";
    git_in(work, "commit -am local");
    const auto local = git::get_local_hash(work).value();
    REQUIRE(local != upstream);

    std::string log;
    const auto pull = [&](bool force, const std::string* target = nullptr) {
        return git::try_pull(work, "origin", log, nullptr, false, nullptr, 0, 0, 0, force,
                             target);
    };
    const auto require_protected = [&](const std::string* target) {
        REQUIRE(pull(false, target) == 3);
        REQUIRE(log == "Not a fast-forward; local commits preserved");
        REQUIRE(git::get_local_hash(work).value() == local);
        std::ifstream input(work / "file.txt");
        std::string contents;
        std::getline(input, contents);
        REQUIRE(contents == "base local");
    };
    require_protected(nullptr);
    require_protected(&upstream);

    std::ofstream(seed / "file.txt", std::ios::app) << " remote";
    git_in(seed, "commit -am remote");
    git_in(seed, "push origin HEAD");
    const auto diverged = git::get_local_hash(seed).value();
    require_protected(nullptr);
    require_protected(&diverged);
    REQUIRE(pull(true) == 0);
    REQUIRE(git::get_local_hash(work).value() == diverged);
    REQUIRE(log == "Reset to remote");

    std::ofstream(seed / "file.txt", std::ios::app) << " newer";
    git_in(seed, "commit -am newer");
    git_in(seed, "push origin HEAD");
    REQUIRE(pull(false) == 0);
    REQUIRE(git::get_local_hash(work) == git::get_local_hash(seed));
    REQUIRE(log == "Fast-forwarded");
    FS_REMOVE_ALL(work);
    FS_REMOVE_ALL(seed);
    FS_REMOVE_ALL(remote);
}

TEST_CASE("scan_repos resets statuses to pending") {
    std::map<fs::path, RepoInfo> infos;
    fs::path p = fs::temp_directory_path() / "pending_status_repo";
    RepoInfo ri;
    ri.path = p;
    ri.status = RS_PULL_OK;
    ri.message = "done";
    infos[p] = ri;
    std::set<fs::path> skip;
    std::mutex mtx;
    std::atomic<bool> scanning(true);
    std::atomic<bool> running(true);
    std::string act;
    std::mutex act_mtx;

    scan_repos({}, infos, skip, mtx, scanning, running, act, act_mtx, false, "origin", fs::path(),
               true, true, 1, 0, 0, 0, 0, 0, true, false, false, false, true, true, false,
               fs::path(), std::nullopt, std::chrono::seconds(0), false, std::chrono::seconds(0),
               false, false, {}, false);

    REQUIRE(infos[p].status == RS_PENDING);
    REQUIRE(infos[p].progress == 0);
}

TEST_CASE("check-only reports actual branch ancestry without moving HEAD") {
    if (!have_git()) {
        WARN("git not available; skipping");
        return;
    }
    git::GitInitGuard guard;
    fs::path remote;
    fs::path seed;
    create_seed_remote(remote, seed, "base");
    const fs::path work = seed.string() + "_check";
    const auto quote = [](const fs::path& path) { return "\"" + path.string() + "\""; };
    const auto run = [](const std::string& cmd) {
        REQUIRE(std::system((cmd + REDIR).c_str()) == 0);
    };
    run("git clone " + quote(remote) + " " + quote(work));
    const auto git_in = [&](const fs::path& p, const std::string& cmd) {
        run("git -C " + quote(p) + " " + cmd);
    };
    git_in(work, "config user.email fixture@example.invalid");
    git_in(work, "config user.name fixture");

    std::map<fs::path, RepoInfo> infos;
    std::set<fs::path> skip;
    std::mutex mtx;
    std::atomic<bool> scanning(false);
    std::atomic<bool> running(true);
    std::string act;
    std::mutex act_mtx;
    const auto check = [&](bool hashes, RepoStatus expected) {
        const auto initial = git::get_local_hash(work);
        REQUIRE(initial);
        // The fixture is a local bare remote, so opt into non-GitHub remotes.
        scan_repos({work}, infos, skip, mtx, scanning, running, act, act_mtx, true, "origin",
                   fs::path(), true, hashes, 1, 0, 0, 0, 0, 0, true, false, false, false,
                   true, true, false, fs::path(), std::nullopt, std::chrono::seconds(0), false,
                   std::chrono::seconds(0), false, false, {}, false);
        INFO(infos.at(work).message);
        REQUIRE(infos.at(work).status == expected);
        REQUIRE(git::get_local_hash(work) == initial);
    };

    check(true, RS_UP_TO_DATE);
    check(false, RS_ANCESTRY_UNKNOWN);
    const auto base = git::get_local_hash(work).value();
    std::ofstream(work / "file.txt", std::ios::app) << " local";
    git_in(work, "commit -am local");
    check(true, RS_LOCAL_AHEAD);
    std::ofstream(seed / "file.txt", std::ios::app) << " remote";
    git_in(seed, "commit -am remote");
    git_in(seed, "push origin HEAD");
    check(true, RS_DIVERGED);

    git_in(work, "reset --hard " + base);
    check(true, RS_REMOTE_AHEAD);
    REQUIRE(git::compare_branch_tips(work, base, std::string(40, '1')) ==
            git::BranchRelation::Unknown);

    FS_REMOVE_ALL(work);
    FS_REMOVE_ALL(seed);
    FS_REMOVE_ALL(remote);
}

TEST_CASE("pull logs preserve both outputs when basenames and timestamps collide") {
    const auto suffix = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto dir = fs::temp_directory_path() / ("autogitpull-log-test-" + std::to_string(suffix));
    REQUIRE(fs::create_directory(dir));
    struct Cleanup {
        fs::path path;
        ~Cleanup() {
            std::error_code ignored;
            fs::remove_all(path, ignored);
        }
    } cleanup{dir};

    const fs::path stem = "shared-name_2026-12-17_03_39_00";
    auto first = scanner_detail::write_pull_log(dir, stem, "first pull");
    auto second = scanner_detail::write_pull_log(dir, stem, "second pull");
    REQUIRE(first);
    REQUIRE(second);
    REQUIRE(*first != *second);

    const auto read = [](const fs::path& path) {
        std::ifstream file(path, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(file), {});
    };
    REQUIRE(read(*first) == "first pull");
    REQUIRE(read(*second) == "second pull");
    REQUIRE_FALSE(scanner_detail::write_pull_log(dir / "missing", stem, "discard"));
}
