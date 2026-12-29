#pragma once

#include <string>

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
                "The first interactive Project Oasis control center.\\n"
                "Core foundation is in progress; no full editor tools\\n"
                "are marked complete yet."
            };
        case OasisPage::Editor:
            return {
                "EDITOR TOOLS",
                "Search, batch editing, group management and\\n"
                "trigger diagnostics are planned. Not implemented yet."
            };
        case OasisPage::Art:
            return {
                "ART STUDIO",
                "Image Trace, gradients, brush dynamics and\\n"
                "decoration tools are planned for later phases."
            };
        case OasisPage::Pipeline:
            return {
                "3D & AI PIPELINE",
                "Blender exchange, 3D-to-2D projection and\\n"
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
    int selectedPercentTenths;
};

inline LevelSnapshot makeLevelSnapshot(
    int objectCount,
    int selectedCount,
    int triggerCount = 0
) noexcept {
    if (objectCount < 0) {
        return {-1, 0, 0, 0, 0, 0};
    }

    auto const selected = selectedCount < 0
        ? 0
        : (selectedCount > objectCount ? objectCount : selectedCount);
    auto const triggers = triggerCount < 0
        ? 0
        : (triggerCount > objectCount ? objectCount : triggerCount);
    auto const unselected = objectCount - selected;
    auto const nonTriggers = objectCount - triggers;
    auto const percentTenths = objectCount == 0
        ? 0
        : static_cast<int>(
            (static_cast<long long>(selected) * 1000LL + objectCount / 2) / objectCount
        );

    return {objectCount, selected, unselected, triggers, nonTriggers, percentTenths};
}

inline std::string formatLevelSnapshot(
    int objectCount,
    int selectedCount,
    int triggerCount = 0
) {
    auto const snapshot = makeLevelSnapshot(objectCount, selectedCount, triggerCount);
    if (snapshot.totalObjects < 0) {
        return "LEVEL SNAPSHOT: No level is open.";
    }

    auto const objectLabel = snapshot.totalObjects == 1 ? " object" : " objects";
    auto const percentWhole = snapshot.selectedPercentTenths / 10;
    auto const percentDecimal = snapshot.selectedPercentTenths % 10;

    auto const triggerLabel = snapshot.triggerObjects == 1 ? " trigger." : " triggers.";
    return "LEVEL SNAPSHOT: " + std::to_string(snapshot.totalObjects) + objectLabel
        + " | " + std::to_string(snapshot.selectedObjects) + " selected ("
        + std::to_string(percentWhole) + "." + std::to_string(percentDecimal) + "%)"
        + " | " + std::to_string(snapshot.triggerObjects) + triggerLabel;
}

} // namespace oasis
