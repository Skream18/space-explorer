#include "systems/ScoreManager.h"

#include <algorithm>
#include <fstream>
#include <utility>

ScoreManager::ScoreManager(std::string bestFile)
    : m_file(std::move(bestFile))
{
    std::ifstream in(m_file);  // closes itself when it goes out of scope (RAII)
    if (!(in >> m_best)) m_best = 0;  // no file yet, or unreadable
}

void ScoreManager::Add(int points)
{
    m_score = std::max(0, m_score + points);
}

bool ScoreManager::SaveIfBest()
{
    if (m_score <= m_best) return false;
    m_best = m_score;
    std::ofstream out(m_file);
    out << m_best << '\n';
    return true;
}
