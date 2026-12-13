#pragma once
// ScoreManager - keeps the score and saves the best one to a text file.

#include <string>

class ScoreManager
{
public:
    explicit ScoreManager(std::string bestFile = "bestscore.txt");

    void Add(int points);  // may be negative; the score never drops below 0
    int  Score() const { return m_score; }
    int  Best() const { return m_best; }

    // Saves if this run beat the record. Returns true if it did.
    bool SaveIfBest();

private:
    std::string m_file;
    int m_score = 0;
    int m_best = 0;
};
