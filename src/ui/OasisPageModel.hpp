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

inline std::string formatLevelSnapshot(int objectCount) {
    if (objectCount < 0) {
        return "LEVEL SNAPSHOT: No level is open.";
    }
    if (objectCount == 1) {
        return "LEVEL SNAPSHOT: 1 object in this level.";
    }
    return "LEVEL SNAPSHOT: " + std::to_string(objectCount) + " objects in this level.";
}

} // namespace oasis
