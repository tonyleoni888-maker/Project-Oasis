#include "../src/analysis/LevelAnalyzer.hpp"

#include <cassert>
#include <string>

int main() {
    using namespace oasis;
    auto clean = analyzeLevel({}, {});
    assert(clean.errorCount == 0 && clean.warningCount == 0 && clean.infoCount == 0);
    assert(clean.issues.empty());
    assert(formatLevelAnalysis(clean).find("No issues found") != std::string::npos);

    GroupDiagnostics diagnostics;
    diagnostics.invalidObjectAssignments = 2;
    diagnostics.invalidGroupAssignments = 1;
    diagnostics.duplicateAssignments = 3;
    diagnostics.singleMemberGroupIds = {8, 21};
    TriggerTargetInspector targets;
    targets.missingTargets = {{4, 99}, {7, 100}};

    auto report = analyzeLevel(diagnostics, targets);
    assert(report.errorCount == 3);
    assert(report.warningCount == 5);
    assert(report.infoCount == 2);
    assert(report.issues.size() == 5);
    assert(std::string(report.issues[0].code) == "invalid-object-slot");
    assert(std::string(report.issues[1].code) == "invalid-group-id");
    assert(std::string(report.issues[2].code) == "duplicate-group-assignment");
    assert(std::string(report.issues[3].code) == "missing-trigger-target");
    assert(std::string(report.issues[4].code) == "single-member-group");

    auto formatted = formatLevelAnalysis(report);
    assert(formatted.find("3 errors | 5 warnings | 2 info") != std::string::npos);
    assert(formatted.find("[ERROR] invalid-object-slot: 2") != std::string::npos);
    assert(formatted.find("[WARNING] missing-trigger-target: 2") != std::string::npos);
    assert(formatted.find("[INFO] single-member-group: 2") != std::string::npos);
    assert(formatted.find("no level data was changed") != std::string::npos);

    GroupDiagnostics singletonsOnly;
    singletonsOnly.singleMemberGroupIds = {12};
    auto singletonReport = analyzeLevel(singletonsOnly, {});
    assert(singletonReport.errorCount == 0 && singletonReport.warningCount == 0);
    assert(singletonReport.infoCount == 1);

    TriggerTargetInspector resolvedOnly;
    resolvedOnly.links = {{2, 5, {0, 1}}};
    auto resolvedReport = analyzeLevel({}, resolvedOnly);
    assert(resolvedReport.errorCount == 0 && resolvedReport.warningCount == 0
        && resolvedReport.infoCount == 0);
}
