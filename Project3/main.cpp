#include <iostream>
#include <vector>
#include <cassert>
#include "Player.hpp"
#include "Leaderboard.hpp"

class TestPlayerStream : public PlayerStream {
private:
    std::vector<Player> players_;
    size_t index_ = 0;

public:
    TestPlayerStream(const std::vector<Player>& players) : players_(players) {}

    Player nextPlayer() override {
        if (index_ < players_.size()) {
            return players_[index_++];
        } else {
            throw std::out_of_range("No more players in stream.");
        }
    }

    size_t remaining() const override {
        return players_.size() - index_;
    }
};

void testRankIncoming() {
    std::vector<Player> samplePlayers = {
        Player("Alice", 100), Player("Bob", 200), Player("Charlie", 150),
        Player("Dana", 300), Player("Eve", 50), Player("Frank", 180),
        Player("Grace", 250), Player("Heidi", 400), Player("Ivan", 120),
        Player("Judy", 220)
    };

    TestPlayerStream stream(samplePlayers);
    size_t reportInterval = 5;

    RankingResult result = Online::rankIncoming(stream, reportInterval);

    // Print top players
    std::cout << "Top Players:\n";
    for (const Player& p : result.top_) {
        std::cout << p.name_ << " - " << p.level_ << "\n";
    }

    // Print cutoffs
    std::cout << "\nCutoff Levels:\n";
    for (const auto& entry : result.cutoffs_) {
        std::cout << entry.first << ": " << entry.second << "\n";
    }

    // Print elapsed time
    std::cout << "\nElapsed time: " << result.elapsed_ << " seconds\n";

    // Assert: top size == reporting interval
    assert(result.top_.size() == reportInterval);

    // Assert: top players are in ascending order of level
    for (size_t i = 1; i < result.top_.size(); ++i) {
        assert(result.top_[i - 1].level_ <= result.top_[i].level_);
    }

    std::cout << "\n✅ Test passed.\n";
}

int main() {
    testRankIncoming();
    return 0;
}