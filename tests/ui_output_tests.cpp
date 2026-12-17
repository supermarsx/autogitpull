#include <sstream>
#include <iostream>
#include "test_common.hpp"
#include "tui.hpp"
#include "ui_loop.hpp"
// Forward declaration of draw_cli from ui_loop.cpp
void draw_cli(const std::vector<fs::path>& all_repos,
              const std::map<fs::path, RepoInfo>& repo_infos, int seconds_left, bool scanning,
              const std::string& action, bool show_skipped, bool show_notgit, int runtime_sec,
              bool show_repo_count, bool session_dates_only, bool censor_names, char censor_char);

TEST_CASE("draw_cli shows active repo count") {
    std::vector<fs::path> repos = {"/a", "/b", "/c", "/d"};
    std::map<fs::path, RepoInfo> infos;
    infos[repos[0]] = RepoInfo{repos[0], RS_UP_TO_DATE, "", "", "", "", "", 0, "", 0, false, false};
    infos[repos[1]] = RepoInfo{repos[1], RS_SKIPPED, "", "", "", "", "", 0, "", 0, false, false};
    infos[repos[2]] = RepoInfo{repos[2], RS_NOT_GIT, "", "", "", "", "", 0, "", 0, false, false};
    infos[repos[3]] = RepoInfo{repos[3], RS_PENDING, "", "", "", "", "", 0, "", 0, false, false};
    std::ostringstream oss;
    auto* old = std::cout.rdbuf(oss.rdbuf());
    draw_cli(repos, infos, 10, false, "Idle", true, false, -1, true, false, false, '*');
    std::cout.rdbuf(old);
    std::string out = oss.str();
    REQUIRE(out.rfind("Repos: 2/4\n", 0) == 0);
}

TEST_CASE("render_header reports repo count") {
    std::vector<fs::path> repos = {"/a", "/b", "/c", "/d"};
    std::map<fs::path, RepoInfo> infos;
    infos[repos[0]] = RepoInfo{repos[0], RS_UP_TO_DATE, "", "", "", "", "", 0, "", 0, false, false};
    infos[repos[1]] = RepoInfo{repos[1], RS_SKIPPED, "", "", "", "", "", 0, "", 0, false, false};
    infos[repos[2]] = RepoInfo{repos[2], RS_NOT_GIT, "", "", "", "", "", 0, "", 0, false, false};
    infos[repos[3]] = RepoInfo{repos[3], RS_PENDING, "", "", "", "", "", 0, "", 0, false, false};
    TuiColors colors = make_tui_colors(true, "", TuiTheme{});
    std::string out =
        render_header(repos, infos, 5, 1, false, "Idle", false, true, "", -1, false, colors);
    REQUIRE(out.find("Repos: 2/4\n") != std::string::npos);
}

TEST_CASE("render_repo_entry censors names") {
    fs::path repo = "/foo/bar";
    RepoInfo ri{repo, RS_UP_TO_DATE, "", "", "", "", "", 0, "", 0, false, false};
    TuiColors colors = make_tui_colors(true, "", TuiTheme{});
    std::string out =
        render_repo_entry(repo, ri, true, true, false, false, false, true, '#', colors);
    REQUIRE(out.find("bar") == std::string::npos);
    REQUIRE(out.find("###") != std::string::npos);
}

TEST_CASE("theme file overrides colors") {
    fs::path theme_path =
        fs::path(__FILE__).parent_path() / ".." / "examples" / "themes" / "light.json";
    TuiTheme theme;
    std::string err;
    REQUIRE(load_theme(theme_path.string(), theme, err));
    TuiColors colors = make_tui_colors(false, "", theme);
    REQUIRE(colors.green == "\033[92m");
}

TEST_CASE("no color option clears codes") {
    TuiColors colors = make_tui_colors(true, "", TuiTheme{});
    REQUIRE(colors.green.empty());
    REQUIRE(colors.reset.empty());
}

TEST_CASE("TUI page keys keep stable positions and clamp to a real page") {
    std::size_t page = 0;
    REQUIRE_FALSE(tui_page_key('r', page, 6, 4));
    REQUIRE_FALSE(tui_page_key('q', page, 6, 4));
    REQUIRE_FALSE(tui_page_key(']', page, 6, 0));
    REQUIRE(tui_page_key('[', page, 6, 4));
    REQUIRE(page == 0);
    REQUIRE(tui_page_key(']', page, 6, 4));
    const auto last = tui_page_bounds(6, page, 4);
    REQUIRE(last.begin == 4);
    REQUIRE(last.end == 6);
    REQUIRE(last.count == 2);
    REQUIRE(tui_page_key(']', page, 3, 4));
    REQUIRE(page == 0);
    REQUIRE(tui_page_key('[', page, 0, 4));
    REQUIRE(page == 0);
}

TEST_CASE("TUI filters do not reorder positions or change full repo count") {
    const std::vector<fs::path> repos{"/alpha", "/hidden", "/gamma"};
    std::map<fs::path, RepoInfo> infos;
    infos[repos[1]].status = RS_SKIPPED;
    const auto frame = [&](std::size_t page, std::size_t rows) {
        return render_tui(repos, infos, 10, 5, false, "Idle", false, false, false, false, false,
                          false, false, false, false, false, false, false, true, "", TuiTheme{},
                          "", -1, false, false, true, false, '*', page, rows);
    };
    const auto first = frame(0, 2);
    REQUIRE(first.find("Page 1/2") != std::string::npos);
    REQUIRE(first.find("Repos: 2/3") != std::string::npos);
    REQUIRE(first.find("alpha") != std::string::npos);
    REQUIRE(first.find("hidden") == std::string::npos);
    REQUIRE(first.find("gamma") == std::string::npos);
    const auto second = frame(1, 2);
    REQUIRE(second.find("gamma") != std::string::npos);
    REQUIRE(second.find("Repos: 2/3") != std::string::npos);
    const auto full = frame(0, 0);
    REQUIRE(full.find("Page ") == std::string::npos);
    REQUIRE(full.find("alpha") < full.find("gamma"));
}
