#pragma once

#include <algorithm>
#include <limits>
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
                "Live object search, selection inspector, group tools\n"
                "and trigger diagnostics are available in this build.\n"
                "Batch editing remains gated on verified undo/redo."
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
    // Indices refer to the current getAllObjects() snapshot, not persistent GD IDs.
    std::vector<int> objectIndices;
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
            result.push_back({assignment.groupId, 1, {assignment.objectIndex}});
        } else {
            ++result.back().objectCount;
            result.back().objectIndices.push_back(assignment.objectIndex);
        }
    }
    return result;
}

inline int groupInspectorPageCount(std::size_t groupCount, std::size_t pageSize) noexcept {
    if (groupCount == 0) return 0;
    if (pageSize == 0) return 1;

    // Division plus remainder avoids overflow in (groupCount + pageSize - 1).
    auto const pages = groupCount / pageSize + (groupCount % pageSize != 0 ? 1 : 0);
    auto const maxPageCount = static_cast<std::size_t>(std::numeric_limits<int>::max());
    return static_cast<int>(std::min(pages, maxPageCount));
}

// Requires each GroupSummary::objectIndices list to be sorted, as returned by analyzeGroups().
inline std::vector<int> groupsForObject(
    std::vector<GroupSummary> const& groups,
    int objectIndex
) {
    std::vector<int> result;
    if (objectIndex < 0) return result;
    for (auto const& group : groups) {
        if (std::binary_search(
                group.objectIndices.begin(), group.objectIndices.end(), objectIndex)) {
            result.push_back(group.groupId);
        }
    }
    return result;
}

inline std::string formatObjectGroupMembership(
    std::vector<GroupSummary> const& groups,
    int objectIndex
) {
    if (objectIndex < 0) return "OBJECT SLOT: Invalid index.";
    auto const memberships = groupsForObject(groups, objectIndex);
    std::string result = "OBJECT SLOT " + std::to_string(objectIndex) + " | GROUPS: ";
    if (memberships.empty()) return result + "none";
    for (std::size_t i = 0; i < memberships.size(); ++i) {
        if (i != 0) result += ", ";
        result += std::to_string(memberships[i]);
    }
    return result;
}

// Requires groups sorted by groupId, as returned by analyzeGroups().
inline GroupSummary const* findGroup(
    std::vector<GroupSummary> const& groups,
    int groupId
) {
    if (groupId <= 0) return nullptr;
    auto const found = std::lower_bound(
        groups.begin(), groups.end(), groupId,
        [](GroupSummary const& group, int id) { return group.groupId < id; }
    );
    if (found == groups.end() || found->groupId != groupId) return nullptr;
    return &*found;
}

inline std::size_t groupMemberPageCount(
    std::size_t memberCount,
    std::size_t pageSize = 12
) {
    if (memberCount == 0) return 0;
    if (pageSize == 0) pageSize = 12;
    // Division plus remainder avoids overflow in (memberCount + pageSize - 1).
    return memberCount / pageSize + (memberCount % pageSize != 0 ? 1 : 0);
}

inline std::vector<int> groupIdsOnPage(
    std::vector<GroupSummary> const& groups,
    int pageIndex = 0,
    std::size_t pageSize = 7
) {
    std::vector<int> result;
    if (groups.empty()) return result;
    if (pageSize == 0) pageSize = 7;
    auto const pageCount = groupInspectorPageCount(groups.size(), pageSize);
    if (pageCount == 0) return {};
    auto const safePage = std::max(0, std::min(pageIndex, pageCount - 1));
    auto const start = static_cast<std::size_t>(safePage) * pageSize;
    auto const end = start + std::min(pageSize, groups.size() - start);
    result.reserve(end - start);
    for (auto index = start; index < end; ++index) {
        result.push_back(groups[index].groupId);
    }
    return result;
}

inline bool selectGroup(
    std::vector<GroupSummary> const& groups,
    int groupId,
    int& selectedGroupId,
    int& memberPage
) {
    if (findGroup(groups, groupId) == nullptr) return false;
    selectedGroupId = groupId;
    memberPage = 0;
    return true;
}

inline std::string formatGroupDetail(
    std::vector<GroupSummary> const& groups,
    int groupId,
    int pageIndex = 0,
    std::size_t pageSize = 12
) {
    auto const* group = findGroup(groups, groupId);
    if (group == nullptr) return "GROUP DETAIL: Group not found.";
    if (pageSize == 0) pageSize = 12;
    auto const pageCount = groupMemberPageCount(group->objectIndices.size(), pageSize);
    if (pageCount == 0) {
        return "GROUP " + std::to_string(groupId) + " | No members.";
    }
    auto const requestedPage = pageIndex < 0 ? std::size_t{0}
        : static_cast<std::size_t>(pageIndex);
    auto const safePage = std::min(requestedPage, pageCount - 1);
    auto const start = safePage * pageSize;
    auto const end = start + std::min(pageSize, group->objectIndices.size() - start);
    std::string result = "GROUP " + std::to_string(groupId)
        + " | " + std::to_string(group->objectIndices.size()) + " members"
        + " | PAGE " + std::to_string(safePage + 1)
        + "/" + std::to_string(pageCount) + " | editor slots: ";
    for (auto index = start; index < end; ++index) {
        if (index != start) result += ", ";
        result += std::to_string(group->objectIndices[index]);
    }
    return result;
}

inline std::string formatGroupInspector(
    std::vector<GroupSummary> const& groups,
    int pageIndex = 0,
    std::size_t pageSize = 7
) {
    if (groups.empty()) return "GROUP INSPECTOR: No regular groups found.";
    if (pageSize == 0) pageSize = 7;
    auto const pageCount = groupInspectorPageCount(groups.size(), pageSize);
    auto const safePage = std::max(0, std::min(pageIndex, pageCount - 1));
    auto const start = static_cast<std::size_t>(safePage) * pageSize;
    auto const end = start + std::min(pageSize, groups.size() - start);
    std::string result = "GROUP INSPECTOR | " + std::to_string(groups.size())
        + " groups | PAGE " + std::to_string(safePage + 1)
        + "/" + std::to_string(pageCount);
    for (auto index = start; index < end; ++index) {
        auto const& group = groups[index];
        result += "\nGROUP " + std::to_string(group.groupId)
            + "  |  " + std::to_string(group.objectCount)
            + (group.objectCount == 1 ? " object" : " objects")
            + "  |  editor slots: ";
        constexpr std::size_t visibleSlots = 8;
        auto const shown = std::min(group.objectIndices.size(), visibleSlots);
        for (std::size_t slot = 0; slot < shown; ++slot) {
            if (slot != 0) result += ", ";
            result += std::to_string(group.objectIndices[slot]);
        }
        if (group.objectIndices.size() > visibleSlots) {
            result += " +" + std::to_string(group.objectIndices.size() - visibleSlots)
                + " more";
        }
    }
    return result;
}


struct TriggerInspector {
    std::vector<int> objectIndices;
};

// The binding's EffectGameObject::m_targetGroupID is property 51.
// These records describe configured target-group references, not proof that
// the target is activated during every possible gameplay path.
struct TriggerTargetAssignment {
    int triggerObjectIndex;
    int targetGroupId;
};

struct TriggerTargetLink {
    int triggerObjectIndex;
    int targetGroupId;
    std::vector<int> targetObjectIndices;
};

struct TriggerTargetInspector {
    std::vector<TriggerTargetLink> links;
    std::vector<TriggerTargetAssignment> missingTargets;
};

inline TriggerTargetInspector analyzeTriggerTargets(
    std::vector<TriggerTargetAssignment> targets,
    std::vector<GroupAssignment> memberships
) {
    targets.erase(
        std::remove_if(targets.begin(), targets.end(),
            [](TriggerTargetAssignment const& target) {
                return target.triggerObjectIndex < 0 || target.targetGroupId <= 0;
            }),
        targets.end()
    );
    std::sort(targets.begin(), targets.end(),
        [](TriggerTargetAssignment const& a, TriggerTargetAssignment const& b) {
            if (a.triggerObjectIndex != b.triggerObjectIndex) {
                return a.triggerObjectIndex < b.triggerObjectIndex;
            }
            return a.targetGroupId < b.targetGroupId;
        });
    targets.erase(
        std::unique(targets.begin(), targets.end(),
            [](TriggerTargetAssignment const& a, TriggerTargetAssignment const& b) {
                return a.triggerObjectIndex == b.triggerObjectIndex
                    && a.targetGroupId == b.targetGroupId;
            }),
        targets.end()
    );

    auto const groups = analyzeGroups(std::move(memberships));
    TriggerTargetInspector result;
    for (auto const& target : targets) {
        auto const* group = findGroup(groups, target.targetGroupId);
        if (!group || group->objectIndices.empty()) {
            result.missingTargets.push_back(target);
            continue;
        }
        result.links.push_back({
            target.triggerObjectIndex,
            target.targetGroupId,
            group->objectIndices
        });
    }
    return result;
}

inline std::size_t saturatingSizeAdd(std::size_t left, std::size_t right) noexcept {
    auto const maximum = std::numeric_limits<std::size_t>::max();
    return left > maximum - right ? maximum : left + right;
}

inline std::string formatTriggerTargets(
    TriggerTargetInspector const& inspector,
    std::size_t visibleReferences = 5
) {
    auto const total = saturatingSizeAdd(
        inspector.links.size(), inspector.missingTargets.size()
    );
    std::string result = "CONFIGURED TARGET GROUPS | "
        + std::to_string(total) + " references | "
        + std::to_string(inspector.missingTargets.size()) + " missing";
    if (total == 0) return result + "\nNo positive target-group IDs found.";
    if (visibleReferences == 0) visibleReferences = 5;

    std::size_t shown = 0;
    for (auto const& link : inspector.links) {
        if (shown >= visibleReferences) break;
        result += "\nTRIGGER SLOT " + std::to_string(link.triggerObjectIndex)
            + " -> GROUP " + std::to_string(link.targetGroupId)
            + " (" + std::to_string(link.targetObjectIndices.size())
            + (link.targetObjectIndices.size() == 1 ? " object)" : " objects)");
        ++shown;
    }
    for (auto const& missing : inspector.missingTargets) {
        if (shown >= visibleReferences) break;
        result += "\nTRIGGER SLOT " + std::to_string(missing.triggerObjectIndex)
            + " -> GROUP " + std::to_string(missing.targetGroupId) + " (missing)";
        ++shown;
    }
    if (total > shown) {
        result += "\n+" + std::to_string(total - shown) + " more references";
    }
    result += "\nRead-only property analysis; no trigger or group data is changed.";
    return result;
}

inline TriggerInspector analyzeTriggers(std::vector<int> objectIndices) {
    objectIndices.erase(
        std::remove_if(objectIndices.begin(), objectIndices.end(),
            [](int index) { return index < 0; }),
        objectIndices.end()
    );
    std::sort(objectIndices.begin(), objectIndices.end());
    objectIndices.erase(std::unique(objectIndices.begin(), objectIndices.end()),
        objectIndices.end());
    return {std::move(objectIndices)};
}

inline std::size_t triggerInspectorPageCount(
    std::size_t triggerCount,
    std::size_t pageSize = 8
) noexcept {
    if (triggerCount == 0) return 0;
    if (pageSize == 0) pageSize = 8;
    return triggerCount / pageSize + (triggerCount % pageSize != 0 ? 1 : 0);
}

inline std::string formatTriggerInspector(
    TriggerInspector const& triggers,
    int pageIndex = 0,
    std::size_t pageSize = 8
) {
    std::string result = "TRIGGER INSPECTOR | "
        + std::to_string(triggers.objectIndices.size())
        + (triggers.objectIndices.size() == 1 ? " trigger" : " triggers");
    if (triggers.objectIndices.empty()) return result + "\nNo trigger objects found.";
    if (pageSize == 0) pageSize = 8;
    auto const pageCount = triggerInspectorPageCount(triggers.objectIndices.size(), pageSize);
    auto const safePage = std::min(
        pageIndex < 0 ? std::size_t{0} : static_cast<std::size_t>(pageIndex),
        pageCount - 1
    );
    auto const start = static_cast<std::size_t>(safePage) * pageSize;
    auto const end = start + std::min(pageSize, triggers.objectIndices.size() - start);
    result += "\nPAGE " + std::to_string(safePage + 1)
        + "/" + std::to_string(pageCount) + " | editor slots: ";
    for (auto index = start; index < end; ++index) {
        if (index != start) result += ", ";
        result += std::to_string(triggers.objectIndices[index]);
    }
    result += "\nRead-only overview; no trigger properties are changed.";
    return result;
}

} // namespace oasis
