#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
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

struct ObjectInspectorSummary {
    std::size_t objectCount = 0;
    std::size_t triggerCount = 0;
    std::vector<int> uniqueGroupIds;
    std::vector<int> commonGroupIds;
    std::vector<int> invalidGroupIds;
    std::vector<int> configuredTargetGroupIds;
};

// Summarize the current selection without changing any source records.
inline ObjectInspectorSummary summarizeObjectInspectorRecords(
    std::vector<ObjectInspectorRecord> const& records
) {
    ObjectInspectorSummary summary;
    summary.objectCount = records.size();
    std::vector<int> commonGroups;
    bool firstRecord = true;
    for (auto const& record : records) {
        if (record.isTrigger) ++summary.triggerCount;
        std::vector<int> valid;
        for (auto const id : record.regularGroupIds) {
            if (id > 0) valid.push_back(id);
            else summary.invalidGroupIds.push_back(id);
        }
        std::sort(valid.begin(), valid.end());
        valid.erase(std::unique(valid.begin(), valid.end()), valid.end());
        summary.uniqueGroupIds.insert(summary.uniqueGroupIds.end(), valid.begin(), valid.end());
        if (firstRecord) {
            commonGroups = valid;
            firstRecord = false;
        } else {
            std::vector<int> intersection;
            std::set_intersection(commonGroups.begin(), commonGroups.end(),
                valid.begin(), valid.end(), std::back_inserter(intersection));
            commonGroups = std::move(intersection);
        }
        if (record.isTrigger && record.hasEffectTargetGroup && record.targetGroupId > 0) {
            summary.configuredTargetGroupIds.push_back(record.targetGroupId);
        }
    }
    auto normalize = [](std::vector<int>& ids) {
        std::sort(ids.begin(), ids.end());
        ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    };
    normalize(summary.uniqueGroupIds);
    normalize(summary.invalidGroupIds);
    normalize(summary.configuredTargetGroupIds);
    summary.commonGroupIds = std::move(commonGroups);
    return summary;
}

inline std::string formatObjectInspectorSummary(ObjectInspectorSummary const& summary) {
    auto formatIds = [](std::vector<int> const& ids) {
        if (ids.empty()) return std::string("none");
        std::string text;
        for (auto const id : ids) {
            if (!text.empty()) text += ",";
            text += std::to_string(id);
        }
        return text;
    };
    return "SELECTION SUMMARY | OBJECTS: " + std::to_string(summary.objectCount)
        + " | TRIGGERS: " + std::to_string(summary.triggerCount)
        + "\nUNIQUE GROUPS: " + formatIds(summary.uniqueGroupIds)
        + " | COMMON TO ALL: " + formatIds(summary.commonGroupIds)
        + "\nINVALID GROUP IDS: " + formatIds(summary.invalidGroupIds)
        + " | TARGET GROUPS: " + formatIds(summary.configuredTargetGroupIds);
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

struct ObjectInspectorDiffRecord {
    int objectIndex = -1;
    bool existedBefore = false;
    bool existsAfter = false;
    bool typeChanged = false;
    std::vector<int> addedGroupIds;
    std::vector<int> removedGroupIds;
    bool targetChanged = false;
    bool beforeHasTargetGroup = false;
    int beforeTargetGroupId = 0;
    bool afterHasTargetGroup = false;
    int afterTargetGroupId = 0;
};

inline std::vector<int> normalizedValidInspectorGroups(
    ObjectInspectorRecord const& record
) {
    std::vector<int> ids;
    for (auto const id : record.regularGroupIds) {
        if (id > 0) ids.push_back(id);
    }
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    return ids;
}

// Compare snapshots by current editor slot. Slots are transient positions, not
// persistent object identities; callers must capture both snapshots in the
// same unchanged editor level and treat the result as a best-effort comparison.
inline std::vector<ObjectInspectorDiffRecord> compareObjectInspectorSnapshots(
    std::vector<ObjectInspectorRecord> const& before,
    std::vector<ObjectInspectorRecord> const& after
) {
    auto oldRecords = normalizeObjectInspectorRecords(before);
    auto newRecords = normalizeObjectInspectorRecords(after);
    std::vector<ObjectInspectorDiffRecord> changes;
    std::size_t oldIndex = 0;
    std::size_t newIndex = 0;
    while (oldIndex < oldRecords.size() || newIndex < newRecords.size()) {
        auto const oldExhausted = oldIndex >= oldRecords.size();
        auto const newExhausted = newIndex >= newRecords.size();
        auto const oldSlot = oldExhausted ? 0 : oldRecords[oldIndex].objectIndex;
        auto const newSlot = newExhausted ? 0 : newRecords[newIndex].objectIndex;
        ObjectInspectorDiffRecord change;
        if (!oldExhausted && (newExhausted || oldSlot < newSlot)) {
            change.objectIndex = oldSlot;
            change.existedBefore = true;
            change.removedGroupIds = normalizedValidInspectorGroups(oldRecords[oldIndex]);
            change.beforeHasTargetGroup = oldRecords[oldIndex].hasEffectTargetGroup;
            change.beforeTargetGroupId = oldRecords[oldIndex].targetGroupId;
            ++oldIndex;
        } else if (!newExhausted && (oldExhausted || newSlot < oldSlot)) {
            change.objectIndex = newSlot;
            change.existsAfter = true;
            change.addedGroupIds = normalizedValidInspectorGroups(newRecords[newIndex]);
            change.afterHasTargetGroup = newRecords[newIndex].hasEffectTargetGroup;
            change.afterTargetGroupId = newRecords[newIndex].targetGroupId;
            ++newIndex;
        } else {
            auto const& oldRecord = oldRecords[oldIndex++];
            auto const& newRecord = newRecords[newIndex++];
            change.objectIndex = oldRecord.objectIndex;
            change.existedBefore = true;
            change.existsAfter = true;
            change.typeChanged = oldRecord.isTrigger != newRecord.isTrigger;
            auto const oldGroups = normalizedValidInspectorGroups(oldRecord);
            auto const newGroups = normalizedValidInspectorGroups(newRecord);
            std::set_difference(newGroups.begin(), newGroups.end(),
                oldGroups.begin(), oldGroups.end(), std::back_inserter(change.addedGroupIds));
            std::set_difference(oldGroups.begin(), oldGroups.end(),
                newGroups.begin(), newGroups.end(), std::back_inserter(change.removedGroupIds));
            change.beforeHasTargetGroup = oldRecord.hasEffectTargetGroup;
            change.beforeTargetGroupId = oldRecord.targetGroupId;
            change.afterHasTargetGroup = newRecord.hasEffectTargetGroup;
            change.afterTargetGroupId = newRecord.targetGroupId;
            change.targetChanged = oldRecord.hasEffectTargetGroup != newRecord.hasEffectTargetGroup
                || (oldRecord.hasEffectTargetGroup
                    && oldRecord.targetGroupId != newRecord.targetGroupId);
        }
        bool const changed = !change.existedBefore || !change.existsAfter
            || change.typeChanged || !change.addedGroupIds.empty()
            || !change.removedGroupIds.empty() || change.targetChanged;
        if (changed) changes.push_back(std::move(change));
    }
    return changes;
}

inline std::string formatObjectInspectorDiff(
    std::vector<ObjectInspectorDiffRecord> const& changes
) {
    auto formatIds = [](std::vector<int> const& ids) {
        if (ids.empty()) return std::string("none");
        std::string text;
        for (auto const id : ids) {
            if (!text.empty()) text += ", ";
            text += std::to_string(id);
        }
        return text;
    };
    auto formatTarget = [](bool exposed, int id) {
        if (!exposed) return std::string("not exposed");
        if (id > 0) return std::to_string(id);
        if (id == 0) return std::string("none");
        return std::string("invalid (") + std::to_string(id) + ")";
    };
    if (changes.empty()) return "SNAPSHOT DIFF: no changes detected.";
    std::string result = "SNAPSHOT DIFF | CHANGED SLOTS: " + std::to_string(changes.size());
    for (auto const& change : changes) {
        result += "\nSLOT " + std::to_string(change.objectIndex) + ": ";
        if (!change.existedBefore) {
            result += "ADDED TO SNAPSHOT";
            if (!change.addedGroupIds.empty()) {
                result += " (GROUPS: " + formatIds(change.addedGroupIds) + ")";
            }
            if (change.afterHasTargetGroup) {
                result += " (TARGET GROUP: "
                    + formatTarget(change.afterHasTargetGroup, change.afterTargetGroupId) + ")";
            }
        } else if (!change.existsAfter) {
            result += "REMOVED FROM SNAPSHOT";
            if (!change.removedGroupIds.empty()) {
                result += " (GROUPS: " + formatIds(change.removedGroupIds) + ")";
            }
            if (change.beforeHasTargetGroup) {
                result += " (TARGET GROUP: "
                    + formatTarget(change.beforeHasTargetGroup, change.beforeTargetGroupId) + ")";
            }
        } else {
            bool hasDetail = false;
            if (change.typeChanged) {
                result += "TYPE CHANGED";
                hasDetail = true;
            }
            if (!change.addedGroupIds.empty()) {
                if (hasDetail) result += "; ";
                result += "GROUPS ADDED: " + formatIds(change.addedGroupIds);
                hasDetail = true;
            }
            if (!change.removedGroupIds.empty()) {
                if (hasDetail) result += "; ";
                result += "GROUPS REMOVED: " + formatIds(change.removedGroupIds);
                hasDetail = true;
            }
            if (change.targetChanged) {
                if (hasDetail) result += "; ";
                result += "TARGET GROUP: "
                    + formatTarget(change.beforeHasTargetGroup, change.beforeTargetGroupId)
                    + " -> "
                    + formatTarget(change.afterHasTargetGroup, change.afterTargetGroupId);
                hasDetail = true;
            }
            if (!hasDetail) result += "CHANGED";
        }
    }
    result += "\nComparison uses transient editor slots, not persistent object IDs.";
    return result;
}

inline std::size_t objectInspectorPageCount(
    std::size_t recordCount, std::size_t pageSize = 4
) noexcept {
    if (recordCount == 0) return 0;
    if (pageSize == 0) pageSize = 4;
    return 1 + (recordCount - 1) / pageSize;
}

struct ObjectInspectorPageRange {
    std::size_t begin = 0;
    std::size_t end = 0;
    std::size_t pageIndex = 0;
    std::size_t pageCount = 0;
};

// Clamp negative and oversized requests; calculate the end without overflowing.
inline ObjectInspectorPageRange getObjectInspectorPageRange(
    std::size_t recordCount,
    int requestedPage,
    std::size_t pageSize = 4
) noexcept {
    if (pageSize == 0) pageSize = 4;
    ObjectInspectorPageRange range;
    range.pageCount = objectInspectorPageCount(recordCount, pageSize);
    if (range.pageCount == 0) return range;
    auto const requested = static_cast<std::size_t>(std::max(0, requestedPage));
    range.pageIndex = std::min(requested, range.pageCount - 1);
    range.begin = range.pageIndex * pageSize;
    range.end = range.begin + std::min(pageSize, recordCount - range.begin);
    return range;
}

inline std::string formatObjectInspectorPage(
    std::vector<ObjectInspectorRecord> const& records,
    int pageIndex = 0,
    std::size_t pageSize = 4
) {
    std::string result = "OBJECT INSPECTOR | " + std::to_string(records.size())
        + (records.size() == 1 ? " selected object" : " selected objects");
    if (records.empty()) return result + "\nSelect one or more objects in the editor.";
    auto const range = getObjectInspectorPageRange(records.size(), pageIndex, pageSize);
    result += "\nPAGE " + std::to_string(range.pageIndex + 1) + "/" + std::to_string(range.pageCount);
    for (auto index = range.begin; index < range.end; ++index) {
        result += "\n\n" + formatObjectInspectorRecord(records[index]);
    }
    result += "\n\nRead-only inspection; no object properties were changed.";
    return result;
}

} // namespace oasis
