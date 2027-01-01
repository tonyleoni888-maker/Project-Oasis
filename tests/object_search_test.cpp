#include "../src/inspector/ObjectSearchModel.hpp"

#include <cassert>
#include <limits>
#include <string>
#include <vector>

int main() {
    using namespace oasis;
    std::vector<ObjectInspectorRecord> records{
        {0, false, {2, 7}, false, 0},
        {1, true, {7}, true, 12},
        {2, false, {}, false, 0},
        {3, true, {12, 7}, true, 7},
        {4, false, {12}, false, 0},
        {5, true, {}, true, 99},
    };

    auto all = searchObjects(records, {});
    assert(all.size() == 6);

    ObjectSearchFilter objectsOnly;
    objectsOnly.type = ObjectTypeFilter::ObjectsOnly;
    auto objects = searchObjects(records, objectsOnly);
    assert(objects.size() == 3);
    assert(objects[0].objectIndex == 0 && objects[2].objectIndex == 4);

    ObjectSearchFilter triggersOnly;
    triggersOnly.type = ObjectTypeFilter::TriggersOnly;
    auto triggers = searchObjects(records, triggersOnly);
    assert(triggers.size() == 3);
    assert(triggers[0].objectIndex == 1 && triggers[2].objectIndex == 5);

    ObjectSearchFilter groupSeven;
    groupSeven.requiredGroupId = 7;
    auto groupMatches = searchObjects(records, groupSeven);
    assert(groupMatches.size() == 3);
    assert(groupMatches[0].objectIndex == 0);
    assert(groupMatches[1].objectIndex == 1);
    assert(groupMatches[2].objectIndex == 3);

    ObjectSearchFilter text;
    text.query = "TRIGGER";
    auto textMatches = searchObjects(records, text);
    assert(textMatches.size() == 3);

    text.query = "target 12";
    auto targetMatches = searchObjects(records, text);
    assert(targetMatches.size() == 1 && targetMatches[0].objectIndex == 1);

    text.query = "SLOT 4";
    auto slotMatches = searchObjects(records, text);
    assert(slotMatches.size() == 1 && slotMatches[0].objectIndex == 4);

    text.query = "object 4";
    slotMatches = searchObjects(records, text);
    assert(slotMatches.size() == 1 && slotMatches[0].objectIndex == 4);

    ObjectSearchFilter combined;
    combined.type = ObjectTypeFilter::TriggersOnly;
    combined.requiredGroupId = 7;
    combined.query = "target 7";
    auto combinedMatches = searchObjects(records, combined);
    assert(combinedMatches.size() == 1 && combinedMatches[0].objectIndex == 3);

    assert(objectSearchPageCount(0, 8) == 0);
    assert(objectSearchPageCount(17, 8) == 3);
    assert(objectSearchPageCount(2, 0) == 1);
    assert(objectSearchPageCount(
        std::numeric_limits<std::size_t>::max(), 1
    ) == std::numeric_limits<std::size_t>::max());
    assert(objectSearchPageCount(
        std::numeric_limits<std::size_t>::max(),
        std::numeric_limits<std::size_t>::max()
    ) == 1);
    auto hugePageRange = getObjectSearchPageRange(
        all.size(), 0, std::numeric_limits<std::size_t>::max());
    assert(hugePageRange.begin == 0 && hugePageRange.end == all.size());
    assert(hugePageRange.pageIndex == 0 && hugePageRange.pageCount == 1);

    auto emptyRange = getObjectSearchPageRange(0, 5, 4);
    assert(emptyRange.begin == 0 && emptyRange.end == 0);
    assert(emptyRange.pageIndex == 0 && emptyRange.pageCount == 0);
    auto firstRange = getObjectSearchPageRange(10, 0, 4);
    assert(firstRange.begin == 0 && firstRange.end == 4);
    assert(firstRange.pageIndex == 0 && firstRange.pageCount == 3);
    auto middleRange = getObjectSearchPageRange(10, 1, 4);
    assert(middleRange.begin == 4 && middleRange.end == 8);
    auto lastRange = getObjectSearchPageRange(10, 2, 4);
    assert(lastRange.begin == 8 && lastRange.end == 10);
    auto clampedRange = getObjectSearchPageRange(10, 99, 4);
    assert(clampedRange.begin == 8 && clampedRange.end == 10);
    assert(clampedRange.pageIndex == 2 && clampedRange.pageCount == 3);
    auto negativeRange = getObjectSearchPageRange(10, -5, 4);
    assert(negativeRange.begin == 0 && negativeRange.end == 4);
    auto zeroSizeRange = getObjectSearchPageRange(2, 0, 0);
    assert(zeroSizeRange.begin == 0 && zeroSizeRange.end == 2);
    auto page1 = formatObjectSearchPage(all, 0, 2);
    auto page2 = formatObjectSearchPage(all, 1, 2);
    auto page3 = formatObjectSearchPage(all, 99, 2);
    assert(page1.find("PAGE 1/3") != std::string::npos);
    assert(page1.find("SLOT 0 | OBJECT | GROUPS: 2,7") != std::string::npos);
    assert(page2.find("SLOT 2 | OBJECT | GROUPS: none") != std::string::npos);
    assert(page3.find("PAGE 3/3") != std::string::npos);
    assert(page3.find("SLOT 5 | TRIGGER | GROUPS: none | TARGET: 99") != std::string::npos);
    assert(formatObjectSearchPage({}, 0).find("No objects match") != std::string::npos);

    std::vector<ObjectInspectorRecord> unordered{
        {8, false, {3}, false, 0},
        {2, true, {3}, true, 5},
        {8, true, {}, true, 9},
        {-1, false, {}, false, 0},
    };
    auto orderedResults = searchObjects(unordered, {});
    assert(orderedResults.size() == 2);
    assert(orderedResults[0].objectIndex == 2);
    assert(orderedResults[1].objectIndex == 8);
    assert(!orderedResults[1].isTrigger); // First duplicate slot is retained.

    // Search is read-only and does not mutate the source snapshot.
    assert(records.size() == 6);
    assert(records[0].regularGroupIds.size() == 2);
}
