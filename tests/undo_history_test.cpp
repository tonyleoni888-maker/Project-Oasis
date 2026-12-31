#include "../src/inspector/UndoHistoryModel.hpp"

#include <cassert>
#include <string>

int main() {
    using namespace oasis;

    auto empty = makeUndoHistorySnapshot(0, 0);
    assert(empty.readable);
    assert(empty.undoCount == 0);
    assert(empty.redoCount == 0);
    assert(formatUndoHistoryStatus(empty).find("Undo entries: 0") != std::string::npos);

    auto populated = makeUndoHistorySnapshot(12, 3);
    assert(populated.readable);
    assert(populated.undoCount == 12);
    assert(populated.redoCount == 3);
    auto formatted = formatUndoHistoryStatus(populated);
    assert(formatted.find("Undo entries: 12") != std::string::npos);
    assert(formatted.find("Redo entries: 3") != std::string::npos);
    assert(formatted.find("\nRedo entries:") != std::string::npos);
    assert(formatted.find("no history action executed") != std::string::npos);

    auto missingUndo = makeUndoHistorySnapshot(std::nullopt, 2);
    auto missingRedo = makeUndoHistorySnapshot(2, std::nullopt);
    assert(!missingUndo.readable);
    assert(!missingRedo.readable);
    assert(formatUndoHistoryStatus(missingUndo) == "NATIVE UNDO / REDO: unavailable");
    assert(formatUndoHistoryStatus(missingRedo) == "NATIVE UNDO / REDO: unavailable");

    return 0;
}
