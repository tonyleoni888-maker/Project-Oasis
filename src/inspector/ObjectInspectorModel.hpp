#pragma once

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace oasis {

struct ObjectInspectorRecord {
    int objectIndex = -1;
    bool isTrigger = false;
    std::vector<int> regularGroupIds;
    bool hasEffectTargetGroup = false;
    int targetGroupId = 0;
};

// Deterministic read-only view. Invalid object slots are discarded;
// duplicate slots keep the first supplied record. Group IDs remain intact
// so malformed/non-positive values are visible in the inspector.
inline std::vector<ObjectInspectorRecord> normalizeObjectInspectorRecords(
    std::vector<ObjectInspectorRecord> records
) {
    records.erase(
        std::remove_if(records.begin(), records.end(),
            [](ObjectInspectorRecord const& record) {
                return record.objectIndex < 0;
            }),
        records.end()
    );
    std::stable_sort(records.begin(), records.end(),
        [](ObjectInspectorRecord const& a, ObjectInspectorRecord const& b) {
            return a.objectIndex < b.objectIndex;
        });
    records.erase(
        std::unique(records.begin(), records.end(),
            [](ObjectInspectorRecord const& a, ObjectInspectorRecord const& b) {
                return a.objectIndex == b.objectIndex;
            }),
        records.end()
    );
    return records;
}

inline std::string formatObjectInspectorRecord(ObjectInspectorRecord const& record) {
    if (record.objectIndex < 0) return "OBJECT INSPECTOR: Invalid editor slot.";
    std::string result = "OBJECT SLOT " + std::to_string(record.objectIndex)
        + (record.isTrigger ? " | TYPE: TRIGGER" : " | TYPE: OBJECT");

    std::vector<int> validGroups;
    std::vector<int> invalidGroups;
    for (auto const groupId : record.regularGroupIds) {
        if (groupId > 0) validGroups.push_back(groupId);
        else invalidGroups.push_back(groupId);
    }
    std::sort(validGroups.begin(), validGroups.end());
    validGroups.erase(std::unique(validGroups.begin(), validGroups.end()), validGroups.end());

    result += "\nREGULAR GROUPS: ";
    if (validGroups.empty()) result += "none";
    for (std::size_t i = 0; i < validGroups.size(); ++i) {
        if (i != 0) result += ", ";
        result += std::to_string(validGroups[i]);
    }
    if (!invalidGroups.empty()) {
        result += "\nINVALID GROUP IDS: ";
        for (std::size_t i = 0; i < invalidGroups.size(); ++i) {
            if (i != 0) result += ", ";
            result += std::to_string(invalidGroups[i]);
        }
    }

    if (record.isTrigger) {
        if (record.hasEffectTargetGroup && record.targetGroupId > 0) {
            result += "\nCONFIGURED TARGET GROUP: " + std::to_string(record.targetGroupId);
        } else if (record.hasEffectTargetGroup && record.targetGroupId == 0) {
            result += "\nCONFIGURED TARGET GROUP: none";
        } else if (record.hasEffectTargetGroup) {
            result += "\nCONFIGURED TARGET GROUP: invalid (" + std::to_string(record.targetGroupId) + ")";
        } else {
            result += "\nCONFIGURED TARGET GROUP: not exposed by this trigger type";
        }
    }
    return result;
}

inline std::size_t objectInspectorPageCount(
    std::size_t recordCount, std::size_t pageSize = 4
) noexcept {
    if (recordCount == 0) return 0;
    if (pageSize == 0) pageSize = 4;
    return (recordCount + pageSize - 1) / pageSize;
}

inline std::string formatObjectInspectorPage(
    std::vector<ObjectInspectorRecord> const& records,
    int pageIndex = 0,
    std::size_t pageSize = 4
) {
    std::string result = "OBJECT INSPECTOR | " + std::to_string(records.size())
        + (records.size() == 1 ? " selected object" : " selected objects");
    if (records.empty()) return result + "\nSelect one or more objects in the editor.";
    if (pageSize == 0) pageSize = 4;
    auto const pageCount = objectInspectorPageCount(records.size(), pageSize);
    auto const safePage = std::max(0, std::min(pageIndex, static_cast<int>(pageCount - 1)));
    auto const start = static_cast<std::size_t>(safePage) * pageSize;
    auto const end = std::min(records.size(), start + pageSize);
    result += "\nPAGE " + std::to_string(safePage + 1) + "/" + std::to_string(pageCount);
    for (auto index = start; index < end; ++index) {
        result += "\n\n" + formatObjectInspectorRecord(records[index]);
    }
    result += "\n\nRead-only inspection; no object properties were changed.";
    return result;
}

} // namespace oasis
