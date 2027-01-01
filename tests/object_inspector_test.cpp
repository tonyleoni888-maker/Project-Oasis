#include "../src/inspector/ObjectInspectorModel.hpp"

#include <cassert>
#include <limits>
#include <string>
#include <vector>

int main() {
    using namespace oasis;
    assert(objectInspectorPageCount(0) == 0);
    assert(objectInspectorPageCount(1) == 1);
    assert(objectInspectorPageCount(9, 4) == 3);
    assert(objectInspectorPageCount(9, 0) == 3);
    auto emptyRange = getObjectInspectorPageRange(0, 7, 4);
    assert(emptyRange.begin == 0 && emptyRange.end == 0);
    assert(emptyRange.pageIndex == 0 && emptyRange.pageCount == 0);
    auto firstRange = getObjectInspectorPageRange(9, 0, 4);
    assert(firstRange.begin == 0 && firstRange.end == 4);
    assert(firstRange.pageIndex == 0 && firstRange.pageCount == 3);
    auto middleRange = getObjectInspectorPageRange(9, 1, 4);
    assert(middleRange.begin == 4 && middleRange.end == 8);
    auto lastRange = getObjectInspectorPageRange(9, 2, 4);
    assert(lastRange.begin == 8 && lastRange.end == 9);
    auto negativeRange = getObjectInspectorPageRange(9, -1, 4);
    assert(negativeRange.begin == 0 && negativeRange.end == 4);
    auto oversizedRange = getObjectInspectorPageRange(9, 99, 4);
    assert(oversizedRange.begin == 8 && oversizedRange.end == 9);
    auto zeroSizeRange = getObjectInspectorPageRange(2, 0, 0);
    assert(zeroSizeRange.begin == 0 && zeroSizeRange.end == 2);

    auto normalized = normalizeObjectInspectorRecords({
        {7, true, {9, 2, 9, 0}, true, 14},
        {-1, false, {}, false, 0},
        {3, false, {}, false, 0},
        {7, false, {88}, false, 0},
        {5, true, {4}, false, 0}
    });
    assert(normalized.size() == 3);
    assert(normalized[0].objectIndex == 3);
    assert(normalized[1].objectIndex == 5);
    assert(normalized[2].objectIndex == 7 && normalized[2].isTrigger);
    assert((normalized[2].regularGroupIds == std::vector<int>{9, 2, 9, 0}));

    auto summary = summarizeObjectInspectorRecords(normalized);
    assert(summary.objectCount == 3);
    assert(summary.triggerCount == 2);
    assert((summary.uniqueGroupIds == std::vector<int>{2, 4, 9}));
    assert(summary.commonGroupIds.empty());
    assert((summary.invalidGroupIds == std::vector<int>{0}));
    assert((summary.configuredTargetGroupIds == std::vector<int>{14}));
    auto summaryText = formatObjectInspectorSummary(summary);
    assert(summaryText.find("OBJECTS: 3 | TRIGGERS: 2") != std::string::npos);
    assert(summaryText.find("UNIQUE GROUPS: 2,4,9") != std::string::npos);
    assert(summaryText.find("TARGET GROUPS: 14") != std::string::npos);

    auto shared = summarizeObjectInspectorRecords({
        {1, false, {3, 5}, false, 0},
        {2, true, {5, 3, 5}, true, 8}
    });
    assert((shared.commonGroupIds == std::vector<int>{3, 5}));
    assert((shared.uniqueGroupIds == std::vector<int>{3, 5}));
    assert((shared.configuredTargetGroupIds == std::vector<int>{8}));

    auto emptySummary = summarizeObjectInspectorRecords({});
    assert(emptySummary.objectCount == 0 && emptySummary.commonGroupIds.empty());

    auto diff = compareObjectInspectorSnapshots(
        {
            {2, false, {3, 5}, false, 0},
            {4, true, {8}, true, 12},
            {9, false, {7}, false, 0}
        },
        {
            {2, true, {3, 6}, true, 15},
            {4, true, {8}, true, 12},
            {10, false, {11}, false, 0}
        }
    );
    assert(diff.size() == 3);
    assert(diff[0].objectIndex == 2 && diff[0].existedBefore && diff[0].existsAfter);
    assert(diff[0].typeChanged && diff[0].targetChanged);
    assert((diff[0].addedGroupIds == std::vector<int>{6}));
    assert((diff[0].removedGroupIds == std::vector<int>{5}));
    assert(diff[1].objectIndex == 9 && diff[1].existedBefore && !diff[1].existsAfter);
    assert((diff[1].removedGroupIds == std::vector<int>{7}));
    assert(diff[2].objectIndex == 10 && !diff[2].existedBefore && diff[2].existsAfter);
    assert((diff[2].addedGroupIds == std::vector<int>{11}));
    auto diffText = formatObjectInspectorDiff(diff);
    assert(diffText.find("GROUPS ADDED: 6") != std::string::npos);
    assert(diffText.find("GROUPS REMOVED: 5") != std::string::npos);
    assert(diffText.find("TARGET GROUP: not exposed -> 15") != std::string::npos);
    assert(diffText.find("SLOT 9: REMOVED FROM SNAPSHOT (GROUPS: 7)") != std::string::npos);
    assert(diffText.find("SLOT 10: ADDED TO SNAPSHOT (GROUPS: 11)") != std::string::npos);
    assert(formatObjectInspectorDiff({}).find("no changes detected") != std::string::npos);
    assert(diffText.find("transient editor slots") != std::string::npos);

    auto unchangedDiff = compareObjectInspectorSnapshots(
        {{1, false, {2, 2}, false, 0}},
        {{1, false, {2}, false, 0}}
    );
    assert(unchangedDiff.empty());

    // INT_MAX is a valid editor slot and must not collide with an exhausted
    // side of the merge walk.
    auto maximumSlotDiff = compareObjectInspectorSnapshots(
        {{(std::numeric_limits<int>::max)(), false, {7}, false, 0}},
        {}
    );
    assert(maximumSlotDiff.size() == 1);
    assert(maximumSlotDiff[0].objectIndex == (std::numeric_limits<int>::max)());
    assert(maximumSlotDiff[0].existedBefore && !maximumSlotDiff[0].existsAfter);
    auto maximumSlotAdded = compareObjectInspectorSnapshots(
        {},
        {{(std::numeric_limits<int>::max)(), false, {8}, false, 0}}
    );
    assert(maximumSlotAdded.size() == 1);
    assert(maximumSlotAdded[0].objectIndex == (std::numeric_limits<int>::max)());
    assert(!maximumSlotAdded[0].existedBefore && maximumSlotAdded[0].existsAfter);

    auto trigger = formatObjectInspectorRecord(normalized[2]);
    assert(trigger.find("OBJECT SLOT 7 | TYPE: TRIGGER") != std::string::npos);
    assert(trigger.find("REGULAR GROUPS: 2, 9") != std::string::npos);
    assert(trigger.find("INVALID GROUP IDS: 0") != std::string::npos);
    assert(trigger.find("CONFIGURED TARGET GROUP: 14") != std::string::npos);

    auto plain = formatObjectInspectorRecord(normalized[0]);
    assert(plain.find("TYPE: OBJECT") != std::string::npos);
    assert(plain.find("REGULAR GROUPS: none") != std::string::npos);
    assert(plain.find("CONFIGURED TARGET GROUP") == std::string::npos);

    assert(formatObjectInspectorRecord({11, true, {}, false, 0}).find(
        "not exposed by this trigger type") != std::string::npos);
    assert(formatObjectInspectorRecord({12, true, {}, true, -3}).find(
        "invalid (-3)") != std::string::npos);
    assert(formatObjectInspectorRecord({13, true, {}, true, 0}).find(
        "CONFIGURED TARGET GROUP: none") != std::string::npos);

    assert(formatObjectInspectorPage({}).find("Select one or more objects") != std::string::npos);
    std::vector<ObjectInspectorRecord> many;
    for (int slot = 0; slot < 9; ++slot) many.push_back({slot, false, {slot + 1}, false, 0});
    auto first = formatObjectInspectorPage(many, 0, 4);
    auto second = formatObjectInspectorPage(many, 1, 4);
    auto last = formatObjectInspectorPage(many, 99, 4);
    assert(first.find("PAGE 1/3") != std::string::npos);
    assert(first.find("OBJECT SLOT 3") != std::string::npos);
    assert(first.find("OBJECT SLOT 4") == std::string::npos);
    assert(second.find("PAGE 2/3") != std::string::npos);
    assert(second.find("OBJECT SLOT 4") != std::string::npos);
    assert(last.find("PAGE 3/3") != std::string::npos);
    assert(last.find("OBJECT SLOT 8") != std::string::npos);
    assert(last.find("Read-only inspection") != std::string::npos);
    assert(first.find('\n') != std::string::npos);
    assert(first.find("\\n") == std::string::npos);
}
