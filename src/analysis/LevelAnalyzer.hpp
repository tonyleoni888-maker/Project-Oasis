#pragma once

#include "../ui/GroupDiagnostics.hpp"
#include "../ui/OasisPageModel.hpp"

#include <algorithm>
#include <limits>
#include <string>
#include <vector>

namespace oasis {

enum class AnalysisSeverity { Info, Warning, Error };

struct LevelAnalysisIssue {
    char const* code;
    AnalysisSeverity severity;
    int count;
    char const* summary;
    std::vector<std::string> details;
};

inline int boundedAnalysisCount(std::size_t count) noexcept {
    auto const maximum = static_cast<std::size_t>(std::numeric_limits<int>::max());
    return static_cast<int>(std::min(count, maximum));
}

inline int addAnalysisCount(int current, int increment) noexcept {
    if (increment <= 0) return current;
    auto const maximum = std::numeric_limits<int>::max();
    return current > maximum - increment ? maximum : current + increment;
}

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
                         int count, char const* summary,
                         std::vector<std::string> details = {}) {
        if (count <= 0) return;
        report.issues.push_back({code, severity, count, summary, std::move(details)});
        switch (severity) {
            case AnalysisSeverity::Error: report.errorCount = addAnalysisCount(report.errorCount, count); break;
            case AnalysisSeverity::Warning: report.warningCount = addAnalysisCount(report.warningCount, count); break;
            case AnalysisSeverity::Info: report.infoCount = addAnalysisCount(report.infoCount, count); break;
        }
    };
    add("invalid-object-slot", AnalysisSeverity::Error,
        groups.invalidObjectAssignments, "Assignments reference invalid object slots.");
    add("invalid-group-id", AnalysisSeverity::Error,
        groups.invalidGroupAssignments, "Assignments contain non-positive group IDs.");
    add("duplicate-group-assignment", AnalysisSeverity::Warning,
        groups.duplicateAssignments, "Repeated object/group assignments were found.");
    std::vector<std::string> missingTargetDetails;
    missingTargetDetails.reserve(triggerTargets.missingTargets.size());
    for (auto const& missing : triggerTargets.missingTargets) {
        missingTargetDetails.push_back(
            "TRIGGER SLOT " + std::to_string(missing.triggerObjectIndex)
            + " -> GROUP " + std::to_string(missing.targetGroupId)
        );
    }
    add("missing-trigger-target", AnalysisSeverity::Warning,
        boundedAnalysisCount(triggerTargets.missingTargets.size()),
        "Configured trigger target groups could not be resolved.",
        std::move(missingTargetDetails));
    add("single-member-group", AnalysisSeverity::Info,
        boundedAnalysisCount(groups.singleMemberGroupIds.size()),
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
        for (auto const& detail : issue.details) result += "\n  " + detail;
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

struct LevelAnalysisPageRange {
    std::size_t begin = 0;
    std::size_t end = 0;
    std::size_t pageIndex = 0;
    std::size_t pageCount = 0;
};

inline LevelAnalysisPageRange getLevelAnalysisPageRange(
    std::size_t issueCount, std::size_t requestedPage, std::size_t pageSize = 3
) noexcept {
    LevelAnalysisPageRange range;
    if (issueCount == 0 || pageSize == 0) return range;

    // Division plus remainder avoids overflow in (issueCount + pageSize - 1).
    range.pageCount = issueCount / pageSize + (issueCount % pageSize != 0 ? 1 : 0);
    range.pageIndex = requestedPage < range.pageCount
        ? requestedPage : range.pageCount - 1;
    range.begin = range.pageIndex * pageSize;
    range.end = range.begin + std::min(pageSize, issueCount - range.begin);
    return range;
}

inline std::size_t levelAnalysisPageCount(
    LevelAnalysisReport const& report, AnalysisFilter filter, std::size_t pageSize = 3
) {
    auto const issues = filterLevelAnalysis(report, filter);
    // A zero page size is a caller mistake; keep real findings accessible.
    auto const safePageSize = pageSize == 0 ? std::size_t{3} : pageSize;
    return getLevelAnalysisPageRange(issues.size(), 0, safePageSize).pageCount;
}

inline std::string formatLevelAnalysisPage(
    LevelAnalysisReport const& report, AnalysisFilter filter,
    std::size_t page, std::size_t pageSize = 3
) {
    auto const issues = filterLevelAnalysis(report, filter);
    // Never mislabel existing findings as empty because a caller passed zero.
    auto const safePageSize = pageSize == 0 ? std::size_t{3} : pageSize;
    auto const range = getLevelAnalysisPageRange(issues.size(), page, safePageSize);
    if (range.pageCount == 0) {
        return "LEVEL ANALYZER | " + std::string(analysisFilterName(filter))
            + "\nTOTALS: " + std::to_string(report.errorCount) + " ERRORS | "
            + std::to_string(report.warningCount) + " WARNINGS | "
            + std::to_string(report.infoCount) + " INFO"
            + "\nNo findings in this filter.";
    }
    auto const start = range.begin;
    auto const end = range.end;
    std::string result = "LEVEL ANALYZER | " + std::string(analysisFilterName(filter))
        + " | PAGE " + std::to_string(range.pageIndex + 1) + "/" + std::to_string(range.pageCount)
        + "\nTOTALS: " + std::to_string(report.errorCount) + " ERRORS | "
        + std::to_string(report.warningCount) + " WARNINGS | "
        + std::to_string(report.infoCount) + " INFO";
    for (auto i = start; i < end; ++i) {
        auto const& issue = issues[i];
        char const* severity = issue.severity == AnalysisSeverity::Error ? "ERROR"
            : issue.severity == AnalysisSeverity::Warning ? "WARNING" : "INFO";
        result += "\n[" + std::string(severity) + "] " + issue.code
            + ": " + std::to_string(issue.count) + " — " + issue.summary;
        constexpr std::size_t maxDetailsPerIssue = 4;
        auto const shownDetails = std::min(maxDetailsPerIssue, issue.details.size());
        for (std::size_t detail = 0; detail < shownDetails; ++detail) {
            result += "\n  " + issue.details[detail];
        }
        if (issue.details.size() > shownDetails) {
            result += "\n  +" + std::to_string(issue.details.size() - shownDetails)
                + " more trigger references";
        }
    }
    result += "\nRead-only report; no level data was changed.";
    return result;
}

} // namespace oasis
