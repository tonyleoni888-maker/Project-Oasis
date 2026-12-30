#pragma once

#include "../ui/GroupDiagnostics.hpp"
#include "../ui/OasisPageModel.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace oasis {

enum class AnalysisSeverity { Info, Warning, Error };

struct LevelAnalysisIssue {
    char const* code;
    AnalysisSeverity severity;
    int count;
    char const* summary;
};

struct LevelAnalysisReport {
    int errorCount = 0;
    int warningCount = 0;
    int infoCount = 0;
    std::vector<LevelAnalysisIssue> issues;
};

// Aggregates verified read-only diagnostics only. It does not infer gameplay
// execution or whether a single-member group is unwanted.
inline LevelAnalysisReport analyzeLevel(
    GroupDiagnostics const& groups,
    TriggerTargetInspector const& triggerTargets
) {
    LevelAnalysisReport report;
    auto add = [&report](char const* code, AnalysisSeverity severity,
                         int count, char const* summary) {
        if (count <= 0) return;
        report.issues.push_back({code, severity, count, summary});
        switch (severity) {
            case AnalysisSeverity::Error: report.errorCount += count; break;
            case AnalysisSeverity::Warning: report.warningCount += count; break;
            case AnalysisSeverity::Info: report.infoCount += count; break;
        }
    };
    add("invalid-object-slot", AnalysisSeverity::Error,
        groups.invalidObjectAssignments, "Assignments reference invalid object slots.");
    add("invalid-group-id", AnalysisSeverity::Error,
        groups.invalidGroupAssignments, "Assignments contain non-positive group IDs.");
    add("duplicate-group-assignment", AnalysisSeverity::Warning,
        groups.duplicateAssignments, "Repeated object/group assignments were found.");
    add("missing-trigger-target", AnalysisSeverity::Warning,
        static_cast<int>(triggerTargets.missingTargets.size()),
        "Configured trigger target groups could not be resolved.");
    add("single-member-group", AnalysisSeverity::Info,
        static_cast<int>(groups.singleMemberGroupIds.size()),
        "Single-member groups are review candidates, not errors.");
    return report;
}

inline std::string formatLevelAnalysis(LevelAnalysisReport const& report) {
    std::string result = "LEVEL ANALYZER | "
        + std::to_string(report.errorCount) + " errors | "
        + std::to_string(report.warningCount) + " warnings | "
        + std::to_string(report.infoCount) + " info";
    if (report.issues.empty()) {
        return result + "\nNo issues found in the available read-only checks.";
    }
    for (auto const& issue : report.issues) {
        char const* severity = "INFO";
        if (issue.severity == AnalysisSeverity::Warning) severity = "WARNING";
        if (issue.severity == AnalysisSeverity::Error) severity = "ERROR";
        result += "\n[" + std::string(severity) + "] "
            + issue.code + ": " + std::to_string(issue.count)
            + " — " + issue.summary;
    }
    result += "\nRead-only checks only; no level data was changed.";
    return result;
}

enum class AnalysisFilter { All, Errors, Warnings, Info };

inline char const* analysisFilterName(AnalysisFilter filter) {
    switch (filter) {
        case AnalysisFilter::Errors: return "ERRORS";
        case AnalysisFilter::Warnings: return "WARNINGS";
        case AnalysisFilter::Info: return "INFO";
        case AnalysisFilter::All: default: return "ALL";
    }
}

inline std::vector<LevelAnalysisIssue> filterLevelAnalysis(
    LevelAnalysisReport const& report, AnalysisFilter filter
) {
    std::vector<LevelAnalysisIssue> result;
    for (auto const& issue : report.issues) {
        bool matches = filter == AnalysisFilter::All
            || (filter == AnalysisFilter::Errors && issue.severity == AnalysisSeverity::Error)
            || (filter == AnalysisFilter::Warnings && issue.severity == AnalysisSeverity::Warning)
            || (filter == AnalysisFilter::Info && issue.severity == AnalysisSeverity::Info);
        if (matches) result.push_back(issue);
    }
    return result;
}

inline std::size_t levelAnalysisPageCount(
    LevelAnalysisReport const& report, AnalysisFilter filter, std::size_t pageSize = 3
) {
    if (pageSize == 0) return 0;
    auto const issues = filterLevelAnalysis(report, filter);
    return (issues.size() + pageSize - 1) / pageSize;
}

inline std::string formatLevelAnalysisPage(
    LevelAnalysisReport const& report, AnalysisFilter filter,
    std::size_t page, std::size_t pageSize = 3
) {
    auto const issues = filterLevelAnalysis(report, filter);
    auto const pages = pageSize == 0 ? 0 : (issues.size() + pageSize - 1) / pageSize;
    if (pages == 0) {
        return "LEVEL ANALYZER | " + std::string(analysisFilterName(filter))
            + "\nNo findings in this filter.";
    }
    if (page >= pages) page = pages - 1;
    auto const start = page * pageSize;
    auto const end = std::min(start + pageSize, issues.size());
    std::string result = "LEVEL ANALYZER | " + std::string(analysisFilterName(filter))
        + " | PAGE " + std::to_string(page + 1) + "/" + std::to_string(pages);
    for (auto i = start; i < end; ++i) {
        auto const& issue = issues[i];
        char const* severity = issue.severity == AnalysisSeverity::Error ? "ERROR"
            : issue.severity == AnalysisSeverity::Warning ? "WARNING" : "INFO";
        result += "\n[" + std::string(severity) + "] " + issue.code
            + ": " + std::to_string(issue.count) + " — " + issue.summary;
    }
    result += "\nRead-only report; no level data was changed.";
    return result;
}

} // namespace oasis
