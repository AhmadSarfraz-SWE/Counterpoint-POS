#pragma once
#include <string>
#include <vector>
#include "Season.h"

using namespace std;

// Reads and writes Seasons.txt (one season per line):
//   SeasonId#StartDate#EndDate#DiscountPercentage#IsActive      e.g.  1#2026-12-01#2026-12-31#15.00#1
class SeasonFileHandler {
public:
    explicit SeasonFileHandler(string seasonFilePath = "Seasons.txt");

    bool isFileAvailable() const;
    vector<Season> loadSeasons() const;
    bool saveSeasons(const vector<Season>& seasons) const;
    const string& filePath() const { return seasonFilePath_; }

private:
    string formatLine(const Season& season) const;
    bool parseLine(const string& rawLine, Season& out) const;

    string seasonFilePath_;
};
