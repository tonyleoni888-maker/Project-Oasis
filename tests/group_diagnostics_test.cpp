#include "../src/ui/GroupDiagnostics.hpp"

#include <cassert>
#include <string>

int main() {
    using namespace oasis;

    auto diagnostics = diagnoseGroups({
        {0, 7}, {1, 7}, {1, 7}, {2, 12}, {3, 0}, {-1, 8}, {8, 9}, {4, -2}
    }, 5);

    assert(diagnostics.invalidObjectAssignments == 2);
    assert(diagnostics.invalidGroupAssignments == 2);
    assert(diagnostics.duplicateAssignments == 1);
    assert((diagnostics.singleMemberGroupIds == std::vector<int>{12}));

    auto report = formatGroupDiagnostics(diagnostics);
    assert(report.find("INVALID OBJECT SLOTS: 2") != std::string::npos);
    assert(report.find("INVALID GROUP IDS: 2") != std::string::npos);
    assert(report.find("DUPLICATE ASSIGNMENTS: 1") != std::string::npos);
    assert(report.find("SINGLE-MEMBER GROUPS: 12") != std::string::npos);

    auto empty = diagnoseGroups({}, 0);
    assert(empty.invalidObjectAssignments == 0);
    assert(empty.invalidGroupAssignments == 0);
    assert(empty.duplicateAssignments == 0);
    assert(empty.singleMemberGroupIds.empty());

    auto invalidCount = diagnoseGroups({{0, 3}}, -1);
    assert(invalidCount.invalidObjectAssignments == 1);
    assert(invalidCount.invalidGroupAssignments == 0);

    auto noSingletons = diagnoseGroups({{0, 4}, {1, 4}}, 2);
    assert(noSingletons.singleMemberGroupIds.empty());
    assert(formatGroupDiagnostics(noSingletons).find("SINGLE-MEMBER GROUPS: none")
        != std::string::npos);

    return 0;
}
