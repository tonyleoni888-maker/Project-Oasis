#pragma once

#include <cstddef>
#include <optional>
#include <string>

namespace oasis {

struct UndoHistorySnapshot {
    bool readable = false;
    std::size_t undoCount = 0;
    std::size_t redoCount = 0;
};

inline UndoHistorySnapshot makeUndoHistorySnapshot(
    std::optional<std::size_t> undoCount,
    std::optional<std::size_t> redoCount
) {
    if (!undoCount || !redoCount) return {};
    return { true, *undoCount, *redoCount };
}

inline std::string formatUndoHistoryStatus(UndoHistorySnapshot const& snapshot) {
    if (!snapshot.readable) return "NATIVE UNDO / REDO: unavailable";
    return "NATIVE UNDO / REDO\nUndo entries: " + std::to_string(snapshot.undoCount)
        + "\nRedo entries: " + std::to_string(snapshot.redoCount)
        + "\nRead-only history status; no history action executed.";
}

} // namespace oasis
