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

    auto noLevel = makeLevelSnapshot(-1, 0, 0);
    assert(noLevel.totalObjects == -1);
    assert(formatLevelSnapshot(-1, 0, 0) == "LEVEL SNAPSHOT: No level is open.");

    auto empty = makeLevelSnapshot(0, 0, 0);
    assert(empty.totalObjects == 0);
    assert(empty.selectedObjects == 0);
    assert(empty.unselectedObjects == 0);
    assert(empty.triggerObjects == 0);
    assert(empty.nonTriggerObjects == 0);
    assert(empty.selectedPercentTenths == 0);
    assert(formatLevelSnapshot(0, 0, 0) == "LEVEL SNAPSHOT: 0 objects | 0 selected (0.0%) | 0 triggers.");

    auto one = makeLevelSnapshot(1, 1, 1);
    assert(one.selectedPercentTenths == 1000);
    assert(one.triggerObjects == 1);
    assert(one.nonTriggerObjects == 0);
    assert(formatLevelSnapshot(1, 1, 1) == "LEVEL SNAPSHOT: 1 object | 1 selected (100.0%) | 1 triggers.");

    auto typical = makeLevelSnapshot(127, 3, 18);
    assert(typical.totalObjects == 127);
    assert(typical.selectedObjects == 3);
    assert(typical.unselectedObjects == 124);
    assert(typical.triggerObjects == 18);
    assert(typical.nonTriggerObjects == 109);
    assert(typical.selectedPercentTenths == 24);
    assert(formatLevelSnapshot(127, 3, 18) == "LEVEL SNAPSHOT: 127 objects | 3 selected (2.4%) | 18 triggers.");

    auto fraction = makeLevelSnapshot(3, 1, 1);
    assert(fraction.selectedPercentTenths == 333);
    assert(formatLevelSnapshot(3, 1, 1) == "LEVEL SNAPSHOT: 3 objects | 1 selected (33.3%) | 1 triggers.");

    auto negativeSelection = makeLevelSnapshot(8, -4, -2);
    assert(negativeSelection.selectedObjects == 0);
    assert(negativeSelection.unselectedObjects == 8);
    assert(negativeSelection.triggerObjects == 0);
    assert(negativeSelection.nonTriggerObjects == 8);
    assert(negativeSelection.selectedPercentTenths == 0);

    auto excessiveCounts = makeLevelSnapshot(8, 99, 99);
    assert(excessiveCounts.selectedObjects == 8);
    assert(excessiveCounts.unselectedObjects == 0);
    assert(excessiveCounts.triggerObjects == 8);
    assert(excessiveCounts.nonTriggerObjects == 0);
    assert(excessiveCounts.selectedPercentTenths == 1000);
}
