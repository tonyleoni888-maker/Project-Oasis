#pragma once

#include "ObjectInspectorModel.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace oasis {

enum class ObjectTypeFilter {
    Any,
    ObjectsOnly,
    TriggersOnly,
};

struct ObjectSearchFilter {
    std::string query;
    ObjectTypeFilter type = ObjectTypeFilter::Any;
    int requiredGroupId = 0; // 0 means no group constraint.
};

inline std::string normalizeSearchText(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

inline bool objectMatchesSearch(
    ObjectInspectorRecord const& record,
    ObjectSearchFilter const& filter
) {
    if (filter.type == ObjectTypeFilter::ObjectsOnly && record.isTrigger) return false;
    if (filter.type == ObjectTypeFilter::TriggersOnly && !record.isTrigger) return false;

    if (filter.requiredGroupId > 0) {
        if (std::find(record.regularGroupIds.begin(), record.regularGroupIds.end(),
                filter.requiredGroupId) == record.regularGroupIds.end()) {
            return false;
        }
    }

    auto query = normalizeSearchText(filter.query);
    if (query.empty()) return true;

    auto const slot = std::to_string(record.objectIndex);
    std::string searchable = "object " + slot + " slot " + slot
        + (record.isTrigger ? " trigger" : " normal");
    for (auto groupId : record.regularGroupIds) {
        searchable += " group " + std::to_string(groupId);
    }
    if (record.hasEffectTargetGroup) {
        searchable += " target " + std::to_string(record.targetGroupId);
    }
    searchable = normalizeSearchText(std::move(searchable));
    return searchable.find(query) != std::string::npos;
}

// Returns copies in deterministic object-slot order; the source snapshot is untouched.
inline std::vector<ObjectInspectorRecord> searchObjects(
    std::vector<ObjectInspectorRecord> const& records,
    ObjectSearchFilter const& filter
) {
    std::vector<ObjectInspectorRecord> results;
    auto orderedRecords = normalizeObjectInspectorRecords(records);
    results.reserve(orderedRecords.size());
    for (auto const& record : orderedRecords) {
        if (objectMatchesSearch(record, filter)) results.push_back(record);
    }
    return results;
}

inline std::size_t objectSearchPageCount(
    std::size_t resultCount,
    std::size_t pageSize = 8
) noexcept {
    if (resultCount == 0) return 0;
    if (pageSize == 0) pageSize = 8;
    return resultCount / pageSize + (resultCount % pageSize != 0 ? 1 : 0);
}

struct ObjectSearchPageRange {
    std::size_t begin = 0;
    std::size_t end = 0;
    std::size_t pageIndex = 0;
    std::size_t pageCount = 0;
};

inline ObjectSearchPageRange getObjectSearchPageRange(
    std::size_t resultCount,
    int requestedPage,
    std::size_t pageSize = 8
) noexcept {
    if (pageSize == 0) pageSize = 8;
    ObjectSearchPageRange range;
    range.pageCount = objectSearchPageCount(resultCount, pageSize);
    if (range.pageCount == 0) return range;
    auto const lastPage = range.pageCount - 1;
    auto const nonNegativePage = static_cast<std::size_t>(std::max(0, requestedPage));
    range.pageIndex = std::min(nonNegativePage, lastPage);
    range.begin = range.pageIndex * pageSize;
    range.end = range.begin + std::min(pageSize, resultCount - range.begin);
    return range;
}

inline std::string formatObjectSearchPage(
    std::vector<ObjectInspectorRecord> const& results,
    int pageIndex = 0,
    std::size_t pageSize = 8
) {
    std::string output = "OBJECT SEARCH | " + std::to_string(results.size())
        + (results.size() == 1 ? " match" : " matches");
    if (results.empty()) return output + "\nNo objects match the current filters.";
    auto const range = getObjectSearchPageRange(results.size(), pageIndex, pageSize);
    output += "\nPAGE " + std::to_string(range.pageIndex + 1) + "/" + std::to_string(range.pageCount);
    for (auto index = range.begin; index < range.end; ++index) {
        auto const& record = results[index];
        output += "\nSLOT " + std::to_string(record.objectIndex)
            + (record.isTrigger ? " | TRIGGER" : " | OBJECT")
            + " | GROUPS: ";
        if (record.regularGroupIds.empty()) {
            output += "none";
        } else {
            for (std::size_t group = 0; group < record.regularGroupIds.size(); ++group) {
                if (group != 0) output += ",";
                output += std::to_string(record.regularGroupIds[group]);
            }
        }
        if (record.hasEffectTargetGroup) {
            output += " | TARGET: " + std::to_string(record.targetGroupId);
        }
    }
    output += "\nRead-only search; no level objects were changed.";
    return output;
}

} // namespace oasis
