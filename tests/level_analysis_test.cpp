#include "../src/analysis/LevelAnalyzer.hpp"

#include <cassert>
#include <limits>
#include <string>

int main() {
    using namespace oasis;
    assert(boundedAnalysisCount(0) == 0);
    assert(boundedAnalysisCount(17) == 17);
    assert(boundedAnalysisCount(std::numeric_limits<std::size_t>::max())
        == std::numeric_limits<int>::max());
    assert(addAnalysisCount(2, 3) == 5);
    assert(addAnalysisCount(std::numeric_limits<int>::max() - 2, 9)
        == std::numeric_limits<int>::max());
    assert(addAnalysisCount(4, -1) == 4);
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
    assert(formatted.find("TRIGGER SLOT 4 -> GROUP 99") != std::string::npos);
    assert(formatted.find("TRIGGER SLOT 7 -> GROUP 100") != std::string::npos);
    assert(formatted.find("[INFO] single-member-group: 2") != std::string::npos);
    assert(formatted.find("no level data was changed") != std::string::npos);

    GroupDiagnostics singletonsOnly;
    singletonsOnly.singleMemberGroupIds = {12};
    auto singletonReport = analyzeLevel(singletonsOnly, {});
    assert(singletonReport.errorCount == 0 && singletonReport.warningCount == 0);
    assert(singletonReport.infoCount == 1);

    auto errors = filterLevelAnalysis(report, AnalysisFilter::Errors);
    auto warnings = filterLevelAnalysis(report, AnalysisFilter::Warnings);
    auto infos = filterLevelAnalysis(report, AnalysisFilter::Info);
    auto all = filterLevelAnalysis(report, AnalysisFilter::All);
    assert(errors.size() == 2 && warnings.size() == 2 && infos.size() == 1);
    assert(all.size() == 5);

    auto countSeverity = [](std::vector<LevelAnalysisIssue> const& issues,
                            AnalysisSeverity severity) {
        int total = 0;
        for (auto const& issue : issues) {
            if (issue.severity == severity) total += issue.count;
        }
        return total;
    };
    assert(countSeverity(all, AnalysisSeverity::Error) == report.errorCount);
    assert(countSeverity(all, AnalysisSeverity::Warning) == report.warningCount);
    assert(countSeverity(all, AnalysisSeverity::Info) == report.infoCount);
    assert(countSeverity(errors, AnalysisSeverity::Error) == report.errorCount);
    assert(countSeverity(warnings, AnalysisSeverity::Warning) == report.warningCount);
    assert(countSeverity(infos, AnalysisSeverity::Info) == report.infoCount);
    assert(countSeverity(errors, AnalysisSeverity::Warning) == 0);
    assert(countSeverity(errors, AnalysisSeverity::Info) == 0);
    assert(countSeverity(warnings, AnalysisSeverity::Error) == 0);
    assert(countSeverity(warnings, AnalysisSeverity::Info) == 0);
    assert(countSeverity(infos, AnalysisSeverity::Error) == 0);
    assert(countSeverity(infos, AnalysisSeverity::Warning) == 0);
    assert(levelAnalysisPageCount(report, AnalysisFilter::All, 2) == 3);
    assert(levelAnalysisPageCount(report, AnalysisFilter::Errors, 1) == 2);
    assert(levelAnalysisPageCount(report, AnalysisFilter::Info, 3) == 1);
    assert(levelAnalysisPageCount(report, AnalysisFilter::Warnings, 0) == 1);

    auto emptyRange = getLevelAnalysisPageRange(0, 0, 3);
    auto firstRange = getLevelAnalysisPageRange(5, 0, 2);
    auto middleRange = getLevelAnalysisPageRange(5, 1, 2);
    auto clampedRange = getLevelAnalysisPageRange(5, 99, 2);
    auto zeroSizeRange = getLevelAnalysisPageRange(5, 0, 0);
    auto hugeRange = getLevelAnalysisPageRange(
        std::numeric_limits<std::size_t>::max(), 0,
        std::numeric_limits<std::size_t>::max()
    );
    assert(emptyRange.begin == 0 && emptyRange.end == 0 && emptyRange.pageCount == 0);
    assert(firstRange.begin == 0 && firstRange.end == 2
        && firstRange.pageIndex == 0 && firstRange.pageCount == 3);
    assert(middleRange.begin == 2 && middleRange.end == 4
        && middleRange.pageIndex == 1 && middleRange.pageCount == 3);
    assert(clampedRange.begin == 4 && clampedRange.end == 5
        && clampedRange.pageIndex == 2 && clampedRange.pageCount == 3);
    assert(zeroSizeRange.begin == 0 && zeroSizeRange.end == 0
        && zeroSizeRange.pageCount == 0);
    assert(hugeRange.begin == 0 && hugeRange.end == std::numeric_limits<std::size_t>::max()
        && hugeRange.pageCount == 1);
    auto firstPage = formatLevelAnalysisPage(report, AnalysisFilter::All, 0, 2);
    auto lastPage = formatLevelAnalysisPage(report, AnalysisFilter::All, 99, 2);
    auto emptyPage = formatLevelAnalysisPage(clean, AnalysisFilter::Info, 5, 3);
    auto zeroSizePage = formatLevelAnalysisPage(report, AnalysisFilter::Warnings, 0, 0);
    assert(firstPage.find("PAGE 1/3") != std::string::npos);
    assert(firstPage.find("TOTALS: 3 ERRORS | 5 WARNINGS | 2 INFO") != std::string::npos);
    assert(firstPage.find("invalid-object-slot") != std::string::npos);
    assert(firstPage.find("missing-trigger-target") == std::string::npos);
    assert(lastPage.find("PAGE 3/3") != std::string::npos);
    assert(lastPage.find("single-member-group") != std::string::npos);
    assert(emptyPage.find("No findings in this filter") != std::string::npos);
    assert(emptyPage.find("TOTALS: 0 ERRORS | 0 WARNINGS | 0 INFO") != std::string::npos);
    assert(zeroSizePage.find("PAGE 1/1") != std::string::npos);
    assert(zeroSizePage.find("missing-trigger-target") != std::string::npos);
    auto warningPage = formatLevelAnalysisPage(report, AnalysisFilter::Warnings, 1, 1);
    assert(warningPage.find("missing-trigger-target") != std::string::npos);
    assert(warningPage.find("TRIGGER SLOT 4 -> GROUP 99") != std::string::npos);
    assert(warningPage.find("TRIGGER SLOT 7 -> GROUP 100") != std::string::npos);

    LevelAnalysisReport manyDetails;
    manyDetails.issues.push_back({
        "missing-trigger-target", AnalysisSeverity::Warning, 5,
        "Configured trigger target groups could not be resolved.",
        {"TRIGGER SLOT 1 -> GROUP 91", "TRIGGER SLOT 2 -> GROUP 92",
         "TRIGGER SLOT 3 -> GROUP 93", "TRIGGER SLOT 4 -> GROUP 94",
         "TRIGGER SLOT 5 -> GROUP 95"}
    });
    auto boundedDetailsPage = formatLevelAnalysisPage(manyDetails, AnalysisFilter::All, 0, 3);
    assert(boundedDetailsPage.find("TRIGGER SLOT 4 -> GROUP 94") != std::string::npos);
    assert(boundedDetailsPage.find("TRIGGER SLOT 5 -> GROUP 95") == std::string::npos);
    assert(boundedDetailsPage.find("+1 more trigger references") != std::string::npos);
    assert(firstPage.find('\n') != std::string::npos);
    assert(firstPage.find("\\n") == std::string::npos);

    TriggerTargetInspector resolvedOnly;
    resolvedOnly.links = {{2, 5, {0, 1}}};
    auto resolvedReport = analyzeLevel({}, resolvedOnly);
    assert(resolvedReport.errorCount == 0 && resolvedReport.warningCount == 0
        && resolvedReport.infoCount == 0);
}
