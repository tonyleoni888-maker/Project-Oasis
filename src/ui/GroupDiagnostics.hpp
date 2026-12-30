#pragma once

#include "OasisPageModel.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace oasis {

struct GroupDiagnostics {
    int invalidObjectAssignments = 0;
    int invalidGroupAssignments = 0;
    int duplicateAssignments = 0;
    std::vector<int> singleMemberGroupIds;
};

// Diagnostics never mutate the supplied data or the Geometry Dash level.
// A repeated valid object/group pair is counted once as a duplicate after
// the first occurrence. Invalid object slots and non-positive group IDs are
// counted separately and excluded from singleton-group analysis.
inline GroupDiagnostics diagnoseGroups(
    std::vector<GroupAssignment> const& assignments,
    int objectCount
) {
    GroupDiagnostics result;
    std::vector<GroupAssignment> valid;
    valid.reserve(assignments.size());

    for (auto const& item : assignments) {
        if (item.objectIndex < 0 || objectCount < 0 || item.objectIndex >= objectCount) {
            ++result.invalidObjectAssignments;
            continue;
        }
        if (item.groupId <= 0) {
            ++result.invalidGroupAssignments;
            continue;
        }
        valid.push_back(item);
    }

    std::sort(valid.begin(), valid.end(),
        [](GroupAssignment const& a, GroupAssignment const& b) {
            if (a.groupId != b.groupId) return a.groupId < b.groupId;
            return a.objectIndex < b.objectIndex;
        });

    for (std::size_t i = 1; i < valid.size(); ++i) {
        if (valid[i].groupId == valid[i - 1].groupId
            && valid[i].objectIndex == valid[i - 1].objectIndex) {
            ++result.duplicateAssignments;
        }
    }

    auto const groups = analyzeGroups(valid);
    for (auto const& group : groups) {
        if (group.objectCount == 1) result.singleMemberGroupIds.push_back(group.groupId);
    }
    return result;
}

inline std::string formatGroupDiagnostics(GroupDiagnostics const& diagnostics) {
    std::string result =
        "INVALID OBJECT SLOTS: " + std::to_string(diagnostics.invalidObjectAssignments)
        + "\nINVALID GROUP IDS: " + std::to_string(diagnostics.invalidGroupAssignments)
        + "\nDUPLICATE ASSIGNMENTS: " + std::to_string(diagnostics.duplicateAssignments)
        + "\nSINGLE-MEMBER GROUPS: ";
    if (diagnostics.singleMemberGroupIds.empty()) return result + "none";

    for (std::size_t i = 0; i < diagnostics.singleMemberGroupIds.size(); ++i) {
        if (i != 0) result += ", ";
        result += std::to_string(diagnostics.singleMemberGroupIds[i]);
    }
    return result;
}

} // namespace oasis
