#pragma once

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

namespace oasis {

enum class OasisPage {
    Overview,
    Editor,
    Art,
    Pipeline,
};

struct PageContent {
    char const* title;
    char const* description;
};

constexpr PageContent getPageContent(OasisPage page) noexcept {
    switch (page) {
        case OasisPage::Overview:
            return {
                "OVERVIEW",
                "The first interactive Project Oasis control center.\n"
                "Core foundation is in progress; no full editor tools\n"
                "are marked complete yet."
            };
        case OasisPage::Editor:
            return {
                "EDITOR TOOLS",
                "Search, batch editing, group management and\n"
                "trigger diagnostics are planned. Not implemented yet."
            };
        case OasisPage::Art:
            return {
                "ART STUDIO",
                "Image Trace, gradients, brush dynamics and\n"
                "decoration tools are planned for later phases."
            };
        case OasisPage::Pipeline:
            return {
                "3D & AI PIPELINE",
                "Blender exchange, 3D-to-2D projection and\n"
                "optional AI assistance are planned. AI stays optional."
            };
    }

    return {"UNKNOWN", "This Project Oasis page is not available."};
}

struct LevelSnapshot {
    int totalObjects;
    int selectedObjects;
    int unselectedObjects;
    int triggerObjects;
    int nonTriggerObjects;
    int uniqueGroups;
    int groupedObjects;
    int ungroupedObjects;
    int groupMemberships;
    int selectedPercentTenths;
};

inline LevelSnapshot makeLevelSnapshot(
    int objectCount,
    int selectedCount,
    int triggerCount = 0,
    int uniqueGroupCount = 0,
    int groupedObjectCount = 0,
    int groupMembershipCount = 0
) noexcept {
    if (objectCount < 0) {
        return {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    }

    auto const selected = selectedCount < 0
        ? 0
        : (selectedCount > objectCount ? objectCount : selectedCount);
    auto const triggers = triggerCount < 0
        ? 0
        : (triggerCount > objectCount ? objectCount : triggerCount);
    auto const unselected = objectCount - selected;
    auto const nonTriggers = objectCount - triggers;
    auto const groups = uniqueGroupCount < 0 ? 0 : uniqueGroupCount;
    auto const grouped = groupedObjectCount < 0
        ? 0
        : (groupedObjectCount > objectCount ? objectCount : groupedObjectCount);
    auto const memberships = groupMembershipCount < grouped ? grouped
        : (groupMembershipCount < 0 ? 0 : groupMembershipCount);
    auto const percentTenths = objectCount == 0
        ? 0
        : static_cast<int>(
            (static_cast<long long>(selected) * 1000LL + objectCount / 2) / objectCount
        );

    return {
        objectCount, selected, unselected, triggers, nonTriggers,
        groups, grouped, objectCount - grouped, memberships, percentTenths
    };
}

inline std::string formatLevelSnapshot(
    int objectCount,
    int selectedCount,
    int triggerCount = 0,
    int uniqueGroupCount = 0,
    int groupedObjectCount = 0,
    int groupMembershipCount = 0
) {
    auto const snapshot = makeLevelSnapshot(
        objectCount, selectedCount, triggerCount,
        uniqueGroupCount, groupedObjectCount, groupMembershipCount
    );
    if (snapshot.totalObjects < 0) {
        return "LEVEL SNAPSHOT: No level is open.";
    }

    auto const objectLabel = snapshot.totalObjects == 1 ? " object" : " objects";
    auto const percentWhole = snapshot.selectedPercentTenths / 10;
    auto const percentDecimal = snapshot.selectedPercentTenths % 10;

    auto const triggerLabel = snapshot.triggerObjects == 1 ? " trigger" : " triggers";
    auto const groupLabel = snapshot.uniqueGroups == 1 ? " group" : " groups";
    return "OBJECTS: " + std::to_string(snapshot.totalObjects) + objectLabel
        + " | SELECTED: " + std::to_string(snapshot.selectedObjects) + " ("
        + std::to_string(percentWhole) + "." + std::to_string(percentDecimal) + "%)\n"
        + "TRIGGERS: " + std::to_string(snapshot.triggerObjects) + triggerLabel
        + " | GROUPS: " + std::to_string(snapshot.uniqueGroups) + groupLabel
        + " | GROUPED: " + std::to_string(snapshot.groupedObjects)
        + " | UNGROUPED: " + std::to_string(snapshot.ungroupedObjects)
        + " | MEMBERSHIPS: " + std::to_string(snapshot.groupMemberships);
}


struct GroupAssignment {
    int objectIndex;
    int groupId;
};

struct GroupSummary {
    int groupId;
    int objectCount;
};

// Produces a deterministic, de-duplicated view of regular group membership.
// Invalid object indices and non-positive group IDs are ignored.
inline std::vector<GroupSummary> analyzeGroups(
    std::vector<GroupAssignment> assignments
) {
    assignments.erase(
        std::remove_if(assignments.begin(), assignments.end(),
            [](GroupAssignment const& item) {
                return item.objectIndex < 0 || item.groupId <= 0;
            }),
        assignments.end()
    );
    std::sort(assignments.begin(), assignments.end(),
        [](GroupAssignment const& a, GroupAssignment const& b) {
            if (a.groupId != b.groupId) return a.groupId < b.groupId;
            return a.objectIndex < b.objectIndex;
        });
    assignments.erase(
        std::unique(assignments.begin(), assignments.end(),
            [](GroupAssignment const& a, GroupAssignment const& b) {
                return a.groupId == b.groupId && a.objectIndex == b.objectIndex;
            }),
        assignments.end()
    );

    std::vector<GroupSummary> result;
    for (auto const& assignment : assignments) {
        if (result.empty() || result.back().groupId != assignment.groupId) {
            result.push_back({assignment.groupId, 1});
        } else {
            ++result.back().objectCount;
        }
    }
    return result;
}

inline std::string formatGroupInspector(std::vector<GroupSummary> const& groups) {
    if (groups.empty()) return "GROUP INSPECTOR: No regular groups found.";
    std::string result = "GROUP INSPECTOR | " + std::to_string(groups.size()) + " groups";
    for (auto const& group : groups) {
        result += "\\nGROUP " + std::to_string(group.groupId)
            + "  |  " + std::to_string(group.objectCount)
            + (group.objectCount == 1 ? " object" : " objects");
    }
    return result;
}

} // namespace oasis
