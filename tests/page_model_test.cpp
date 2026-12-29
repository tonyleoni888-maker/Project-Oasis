#include "../src/ui/OasisPageModel.hpp"

#include <cassert>
#include <string_view>

int main() {
    using namespace oasis;

    auto overview = getPageContent(OasisPage::Overview);
    assert(std::string_view(overview.title) == "OVERVIEW");
    assert(std::string_view(overview.description).find("control center") != std::string_view::npos);

    auto editor = getPageContent(OasisPage::Editor);
    assert(std::string_view(editor.title) == "EDITOR TOOLS");
    assert(std::string_view(editor.description).find("Not implemented yet") != std::string_view::npos);

    auto art = getPageContent(OasisPage::Art);
    assert(std::string_view(art.title) == "ART STUDIO");

    auto pipeline = getPageContent(OasisPage::Pipeline);
    assert(std::string_view(pipeline.title) == "3D & AI PIPELINE");
    assert(std::string_view(pipeline.description).find("AI stays optional") != std::string_view::npos);

    assert(formatLevelSnapshot(-1, 0) == "LEVEL SNAPSHOT: No level is open.");
    assert(formatLevelSnapshot(0, 0) == "LEVEL SNAPSHOT: 0 objects | 0 selected.");
    assert(formatLevelSnapshot(1, 1) == "LEVEL SNAPSHOT: 1 object | 1 selected.");
    assert(formatLevelSnapshot(127, 3) == "LEVEL SNAPSHOT: 127 objects | 3 selected.");
    assert(formatLevelSnapshot(8, -4) == "LEVEL SNAPSHOT: 8 objects | 0 selected.");
}
