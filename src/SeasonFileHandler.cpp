#include "SeasonFileHandler.h"
#include <fstream>
#include <utility>
#include "HashFileUtil.h"

using namespace std;

namespace {
    constexpr int kSeasonFieldCount = 5;
} // namespace

SeasonFileHandler::SeasonFileHandler(string seasonFilePath)
    : seasonFilePath_(move(seasonFilePath)) {
}

bool SeasonFileHandler::isFileAvailable() const {
    ifstream in(seasonFilePath_);
    return in.is_open();
}

string SeasonFileHandler::formatLine(const Season& season) const {
    ostringstream oss;
    oss << season.getId() << '#'
        << hashfile::encodeToken(season.getStartDate()) << '#'
        << hashfile::encodeToken(season.getEndDate()) << '#'
        << hashfile::formatDouble(season.getDiscountPercentage()) << '#'
        << (season.isActive() ? 1 : 0);
    return oss.str();
}

bool SeasonFileHandler::parseLine(const string& rawLine, Season& out) const {
    string line = rawLine;
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (hashfile::trim(line).empty()) {
        return false;
    }

    vector<string> fields = hashfile::splitByHash(line);
    if (static_cast<int>(fields.size()) != kSeasonFieldCount) {
        return false;
    }

    double idValue = 0.0;
    double percent = 0.0;
    double activeValue = 0.0;
    if (!hashfile::parseDouble(fields[0], idValue)
        || !hashfile::parseDouble(fields[3], percent)
        || !hashfile::parseDouble(fields[4], activeValue)) {
        return false;
    }
    if (idValue < 1.0 || idValue != static_cast<int>(idValue)) {
        return false;
    }
    if (activeValue != 0.0 && activeValue != 1.0) {
        return false;
    }

    Season candidate(static_cast<int>(idValue),
                     hashfile::decodeToken(fields[1]),
                     hashfile::decodeToken(fields[2]),
                     percent,
                     activeValue == 1.0);
    if (!candidate.isValid()) {
        return false;
    }
    out = candidate;
    return true;
}

vector<Season> SeasonFileHandler::loadSeasons() const {
    vector<Season> seasons;
    ifstream in(seasonFilePath_, ios::in);
    if (!in.is_open()) {
        return seasons;
    }
    string line;
    while (getline(in, line)) {
        Season parsed;
        if (parseLine(line, parsed)) {
            seasons.push_back(parsed);
        }
    }
    return seasons;
}

bool SeasonFileHandler::saveSeasons(const vector<Season>& seasons) const {
    vector<string> lines;
    lines.reserve(seasons.size());
    for (const auto& season : seasons) {
        if (!season.isValid()) {
            return false;
        }
        lines.push_back(formatLine(season));
    }
    return hashfile::writeLinesAtomic(seasonFilePath_, lines);
}
