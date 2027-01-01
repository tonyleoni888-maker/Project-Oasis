#include "../src/ui/OasisPageModel.hpp"

#include <cassert>
#include <limits>
#include <string_view>

int main() {
    assert(oasis::saturatingSizeAdd(0, 0) == 0);
    assert(oasis::saturatingSizeAdd(4, 7) == 11);
    assert(oasis::saturatingSizeAdd(std::numeric_limits<std::size_t>::max(), 1)
        == std::numeric_limits<std::size_t>::max());
    using namespace oasis;
    assert(std::string_view(getPageContent(OasisPage::Overview).title) == "OVERVIEW");
    assert(std::string_view(getPageContent(OasisPage::Editor).description).find("Live object search") != std::string_view::npos);\n    assert(std::string_view(getPageContent(OasisPage::Editor).description).find("undo/redo") != std::string_view::npos);
    assert(std::string_view(getPageContent(OasisPage::Art).title) == "ART STUDIO");
    assert(std::string_view(getPageContent(OasisPage::Pipeline).description).find("AI stays optional") != std::string_view::npos);

    auto none = makeLevelSnapshot(-1, 0);
    assert(none.totalObjects == -1);
    assert(formatLevelSnapshot(-1, 0) == "LEVEL SNAPSHOT: No level is open.");

    auto empty = makeLevelSnapshot(0, 0);
    assert(empty.totalObjects == 0 && empty.selectedObjects == 0);
    assert(empty.uniqueGroups == 0 && empty.groupedObjects == 0);
    assert(empty.ungroupedObjects == 0 && empty.groupMemberships == 0);

    auto one = makeLevelSnapshot(1, 1, 1, 1, 1, 1);
    assert(one.selectedPercentTenths == 1000 && one.triggerObjects == 1);
    assert(one.uniqueGroups == 1 && one.groupedObjects == 1);
    assert(one.ungroupedObjects == 0 && one.groupMemberships == 1);

    auto typical = makeLevelSnapshot(127, 3, 18, 24, 91, 116);
    assert(typical.totalObjects == 127 && typical.selectedObjects == 3);
    assert(typical.unselectedObjects == 124 && typical.selectedPercentTenths == 24);
    assert(typical.triggerObjects == 18 && typical.nonTriggerObjects == 109);
    assert(typical.uniqueGroups == 24 && typical.groupedObjects == 91);
    assert(typical.ungroupedObjects == 36 && typical.groupMemberships == 116);
    auto report = formatLevelSnapshot(127, 3, 18, 24, 91, 116);
    assert(report.find('\n') != std::string::npos);
    assert(report.find("GROUPS: 24 groups") != std::string::npos);
    assert(report.find("UNGROUPED: 36") != std::string::npos);
    assert(report.find("MEMBERSHIPS: 116") != std::string::npos);

    auto groupDetails = analyzeGroups({
        {4, 12}, {2, 7}, {1, 12}, {4, 7}, {4, 12},
        {-1, 8}, {3, 0}, {5, -2}, {2, 7}
    });
    assert(groupDetails.size() == 2);
    assert(groupDetails[0].groupId == 7 && groupDetails[0].objectCount == 2);
    assert((groupDetails[0].objectIndices == std::vector<int>{2, 4}));
    assert(groupDetails[1].groupId == 12 && groupDetails[1].objectCount == 2);
    assert((groupDetails[1].objectIndices == std::vector<int>{1, 4}));
    assert((groupsForObject(groupDetails, 4) == std::vector<int>{7, 12}));
    assert((groupsForObject(groupDetails, 2) == std::vector<int>{7}));
    assert(groupsForObject(groupDetails, 99).empty());
    assert(groupsForObject(groupDetails, -1).empty());
    assert(formatObjectGroupMembership(groupDetails, 4) == "OBJECT SLOT 4 | GROUPS: 7, 12");
    assert(formatObjectGroupMembership(groupDetails, 99) == "OBJECT SLOT 99 | GROUPS: none");
    assert(formatObjectGroupMembership(groupDetails, -1) == "OBJECT SLOT: Invalid index.");
    assert(findGroup(groupDetails, 7) != nullptr);
    assert(findGroup(groupDetails, 7)->objectCount == 2);
    assert(findGroup(groupDetails, 999) == nullptr);
    assert(findGroup(groupDetails, -1) == nullptr);
    assert(groupMemberPageCount(0, 12) == 0);
    assert(groupMemberPageCount(25, 12) == 3);
    assert(groupMemberPageCount(0, 0) == 0);
    assert(groupMemberPageCount(
        std::numeric_limits<std::size_t>::max(), 1
    ) == std::numeric_limits<std::size_t>::max());
    assert(groupMemberPageCount(
        std::numeric_limits<std::size_t>::max(),
        std::numeric_limits<std::size_t>::max()
    ) == 1);
    assert(formatGroupDetail(groupDetails, 7) ==
        "GROUP 7 | 2 members | PAGE 1/1 | editor slots: 2, 4");
    assert(formatGroupDetail(groupDetails, 999) == "GROUP DETAIL: Group not found.");
    assert(formatGroupDetail(groupDetails, 7, 0, 0) ==
        "GROUP 7 | 2 members | PAGE 1/1 | editor slots: 2, 4");
    std::vector<GroupSummary> emptyMembers{{88, 0, {}}};
    assert(formatGroupDetail(emptyMembers, 88) == "GROUP 88 | No members.");
    assert(groupMemberPageCount(1, 0) == 1);
    std::vector<GroupSummary> largeGroup{{44, 25, {}}};
    for (int slot = 0; slot < 25; ++slot) {
        largeGroup[0].objectIndices.push_back(slot * 2);
    }
    auto detailPage1 = formatGroupDetail(largeGroup, 44, 0, 12);
    auto detailPage2 = formatGroupDetail(largeGroup, 44, 1, 12);
    auto detailPage3 = formatGroupDetail(largeGroup, 44, 99, 12);
    assert(detailPage1.find("PAGE 1/3 | editor slots: 0, 2, 4") != std::string::npos);
    assert(detailPage2.find("PAGE 2/3 | editor slots: 24, 26, 28") != std::string::npos);
    assert(detailPage3.find("PAGE 3/3 | editor slots: 48") != std::string::npos);
    auto groupReport = formatGroupInspector(groupDetails);
    assert(groupReport.find("GROUP 7  |  2 objects") != std::string::npos);
    assert(groupReport.find("GROUP 12  |  2 objects") != std::string::npos);
    assert(groupReport.find("editor slots: 2, 4") != std::string::npos);
    assert(groupReport.find("editor slots: 1, 4") != std::string::npos);
    assert(groupReport.find('\n') != std::string::npos);
    auto manyMembers = analyzeGroups({
        {9, 44}, {2, 44}, {7, 44}, {1, 44}, {8, 44},
        {3, 44}, {6, 44}, {4, 44}, {5, 44}, {10, 44}
    });
    assert(manyMembers.size() == 1);
    assert(manyMembers[0].objectCount == 10);
    auto overflowReport = formatGroupInspector(manyMembers);
    assert(overflowReport.find("editor slots: 1, 2, 3, 4, 5, 6, 7, 8 +2 more") != std::string::npos);
    assert(formatGroupInspector({}) == "GROUP INSPECTOR: No regular groups found.");
    std::vector<GroupSummary> manyGroups;
    for (int id = 1; id <= 16; ++id) manyGroups.push_back({id, id + 1, {}});
    assert(groupInspectorPageCount(manyGroups.size(), 7) == 3);
    auto firstPage = formatGroupInspector(manyGroups, 0, 7);
    auto secondPage = formatGroupInspector(manyGroups, 1, 7);
    auto lastPage = formatGroupInspector(manyGroups, 99, 7);
    assert(firstPage.find("PAGE 1/3") != std::string::npos);
    assert(firstPage.find("GROUP 7  |  8 objects") != std::string::npos);
    assert(firstPage.find("GROUP 8  |") == std::string::npos);
    assert(secondPage.find("PAGE 2/3") != std::string::npos);
    assert(secondPage.find("GROUP 8  |  9 objects") != std::string::npos);
    assert(lastPage.find("PAGE 3/3") != std::string::npos);
    assert(lastPage.find("GROUP 16  |  17 objects") != std::string::npos);
    assert(groupInspectorPageCount(0, 7) == 0);
    assert(groupInspectorPageCount(3, 0) == 1);
    assert(groupInspectorPageCount(0, 0) == 0);
    assert(groupInspectorPageCount(
        std::numeric_limits<std::size_t>::max(), 1
    ) == std::numeric_limits<int>::max());
    assert(groupInspectorPageCount(
        std::numeric_limits<std::size_t>::max(),
        std::numeric_limits<std::size_t>::max()
    ) == 1);
    assert((groupIdsOnPage(manyGroups, 0, 7) ==
        std::vector<int>{1, 2, 3, 4, 5, 6, 7}));
    assert((groupIdsOnPage(manyGroups, 1, 7) ==
        std::vector<int>{8, 9, 10, 11, 12, 13, 14}));
    assert((groupIdsOnPage(manyGroups, 99, 7) ==
        std::vector<int>{15, 16}));
    assert((groupIdsOnPage(manyGroups, 0, 0) ==
        std::vector<int>{1, 2, 3, 4, 5, 6, 7}));
    assert((groupIdsOnPage(manyGroups, 0,
        std::numeric_limits<std::size_t>::max()) ==
        std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}));
    auto hugeGroupPage = formatGroupInspector(
        manyGroups, 0, std::numeric_limits<std::size_t>::max());
    assert(hugeGroupPage.find("PAGE 1/1") != std::string::npos);
    assert(hugeGroupPage.find("GROUP 16  |  17 objects") != std::string::npos);
    assert(groupIdsOnPage({}, 0, 7).empty());
    assert(groupIdsOnPage({}, 99, 7).empty());
    assert(groupIdsOnPage({}, (std::numeric_limits<int>::max)(),
        std::numeric_limits<std::size_t>::max()).empty());
    int selectedGroup = 0;
    int memberPage = 2;
    assert(selectGroup(manyGroups, 9, selectedGroup, memberPage));
    assert(selectedGroup == 9 && memberPage == 0);
    assert(!selectGroup(manyGroups, 999, selectedGroup, memberPage));
    assert(selectedGroup == 9 && memberPage == 0);

    auto negative = makeLevelSnapshot(8, -4, -2, -3, -9, -5);
    assert(negative.selectedObjects == 0 && negative.triggerObjects == 0);
    assert(negative.uniqueGroups == 0 && negative.groupedObjects == 0);
    assert(negative.ungroupedObjects == 8 && negative.groupMemberships == 0);

    auto excessive = makeLevelSnapshot(8, 99, 99, 4, 99, 1);
    assert(excessive.selectedObjects == 8 && excessive.triggerObjects == 8);
    assert(excessive.groupedObjects == 8 && excessive.ungroupedObjects == 0);
    assert(excessive.groupMemberships == 8);

    auto triggerSlots = analyzeTriggers({9, 2, 9, -1, 4, 2, 0});
    assert((triggerSlots.objectIndices == std::vector<int>{0, 2, 4, 9}));
    assert(triggerInspectorPageCount(triggerSlots.objectIndices.size(), 2) == 2);
    assert(formatTriggerInspector(triggerSlots) ==
        "TRIGGER INSPECTOR | 4 triggers\nPAGE 1/1 | editor slots: 0, 2, 4, 9"
        "\nRead-only overview; no trigger properties are changed.");
    auto noTriggers = analyzeTriggers({-1, -8});
    assert(noTriggers.objectIndices.empty());
    assert(triggerInspectorPageCount(0, 8) == 0);
    assert(triggerInspectorPageCount(
        std::numeric_limits<std::size_t>::max(), 1
    ) == std::numeric_limits<std::size_t>::max());
    assert(triggerInspectorPageCount(
        std::numeric_limits<std::size_t>::max(),
        std::numeric_limits<std::size_t>::max()
    ) == 1);
    assert(formatTriggerInspector(noTriggers) ==
        "TRIGGER INSPECTOR | 0 triggers\nNo trigger objects found.");
    auto oneTrigger = analyzeTriggers({3, 3});
    assert(formatTriggerInspector(oneTrigger).find("1 trigger") != std::string::npos);
    auto manyTriggers = analyzeTriggers({0, 1, 2, 3, 4});
    assert(triggerInspectorPageCount(manyTriggers.objectIndices.size(), 2) == 3);
    auto triggerPage1 = formatTriggerInspector(manyTriggers, 0, 2);
    auto triggerPage2 = formatTriggerInspector(manyTriggers, 1, 2);
    auto triggerPage3 = formatTriggerInspector(manyTriggers, 99, 2);
    assert(triggerPage1.find("PAGE 1/3 | editor slots: 0, 1") != std::string::npos);
    assert(triggerPage2.find("PAGE 2/3 | editor slots: 2, 3") != std::string::npos);
    assert(triggerPage3.find("PAGE 3/3 | editor slots: 4") != std::string::npos);
    assert(formatTriggerInspector(manyTriggers, 0, 0).find("PAGE 1/1") != std::string::npos);
    auto hugeTriggerPage = formatTriggerInspector(
        manyTriggers, 0, std::numeric_limits<std::size_t>::max());
    assert(hugeTriggerPage.find("PAGE 1/1 | editor slots: 0, 1, 2, 3, 4")
        != std::string::npos);

    auto targetInspector = analyzeTriggerTargets(
        {{9, 7}, {3, 99}, {9, 7}, {-1, 8}, {8, 0}, {2, -4}},
        {{1, 7}, {2, 7}, {4, 8}, {4, 7}, {-1, 9}, {5, 0}}
    );
    assert(targetInspector.links.size() == 1);
    assert(targetInspector.links[0].triggerObjectIndex == 9);
    assert(targetInspector.links[0].targetGroupId == 7);
    assert((targetInspector.links[0].targetObjectIndices == std::vector<int>{1, 2, 4}));
    assert(targetInspector.missingTargets.size() == 1);
    assert(targetInspector.missingTargets[0].triggerObjectIndex == 3);
    assert(targetInspector.missingTargets[0].targetGroupId == 99);
    auto targetReport = formatTriggerTargets(targetInspector);
    assert(targetReport.find("2 references | 1 missing") != std::string::npos);
    assert(targetReport.find('\n') != std::string::npos);
    assert(targetReport.find("\\n") == std::string::npos);
    assert(targetReport.find("TRIGGER SLOT 9 -> GROUP 7 (3 objects)") != std::string::npos);
    assert(targetReport.find("TRIGGER SLOT 3 -> GROUP 99 (missing)") != std::string::npos);
    assert(formatTriggerTargets({}).find("0 references | 0 missing") != std::string::npos);
    auto manyTargetRefs = analyzeTriggerTargets(
        {{8, 99}, {1, 7}, {2, 7}, {3, 8}, {4, 77}},
        {{1, 7}, {2, 7}, {3, 8}}
    );
    assert(manyTargetRefs.links.size() == 3);
    assert(manyTargetRefs.missingTargets.size() == 2);
    assert(formatTriggerTargets(manyTargetRefs, 2).find("+3 more references") != std::string::npos);
}
