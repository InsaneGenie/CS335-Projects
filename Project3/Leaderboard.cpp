#include "Leaderboard.hpp"
#include <algorithm>
#include <math.h>
#include <chrono>
#include <iterator>   // for std::distance, std::advance, std::next
#include <utility>    // for std::move
/**
 * @brief Constructor for RankingResult with top players, cutoffs, and elapsed time.
 *
 * @param top Vector of top-ranked Player objects, in sorted order.
 * @param cutoffs Map of player count thresholds to minimum level cutoffs.
 *   NOTE: This is only ever non-empty for Online::rankIncoming().
 *         This parameter & the corresponding member should be empty
 *         for all Offline algorithms.
 * @param elapsed Time taken to calculate the ranking, in seconds.
 */
RankingResult::RankingResult(const std::vector<Player>& top, const std::unordered_map<size_t, size_t>& cutoffs, double elapsed)
    : top_ { top }
    , cutoffs_ { cutoffs }
    , elapsed_ { elapsed }
{
}

namespace Offline{
    RankingResult heapRank(std::vector<Player>& players){
        auto start = std::chrono::high_resolution_clock::now();
        int topCount = std::floor(0.1 * players.size());
        std::make_heap(players.begin(), players.end());
        for (int i = 0; i < topCount; ++i){
            std::pop_heap(players.begin(),players.end() - i);
        }
        std::sort(players.end() - topCount, players.end());
        RankingResult result;
        result.top_ = std::vector<Player>(players.end() - topCount, players.end());
        result.elapsed_ = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start).count();
        return result;

    }
    RankingResult quickSelectRank(std::vector<Player>& players) {
        auto start = std::chrono::high_resolution_clock::now();
        int topN = std::floor(0.1 * players.size());
        int cutoffIdx = players.size() - topN;
    
        // Move topN players to the end
        quickSelect(players, 0, players.size() - 1, cutoffIdx);
    
        // Sort only the topN players (from cutoffIdx to end)
        quickSort(players, cutoffIdx, players.size() - 1);
    
        RankingResult result;
        result.top_ = std::vector<Player>(players.begin() + cutoffIdx, players.end());
        result.elapsed_ = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::high_resolution_clock::now() - start
        ).count();
    
        return result;
    }
    int partition(std::vector<Player>& players, int left, int right) {
        Player pivot = players[right];
        int i = left;
        for (int j = left; j < right; ++j) {
            if (players[j] < pivot) {
                std::swap(players[i], players[j]);
                ++i;
            }
        }
        std::swap(players[i], players[right]);
        return i;
    }
    void quickSelect(std::vector<Player>& players, int left, int right, int k) {
        if (left < right) {
            int pivotIdx = partition(players, left, right);
            if (pivotIdx == k) {
                return;
            } else if (pivotIdx < k) {
                quickSelect(players, pivotIdx + 1, right, k);
            } else {
                quickSelect(players, left, pivotIdx - 1, k);
            }
        }
    }
    void quickSort(std::vector<Player>& players, int left, int right) {
        if (left < right) {
            int pivotIdx = partition(players, left, right);
            quickSort(players, left, pivotIdx - 1);
            quickSort(players, pivotIdx + 1, right);
        }
    }
}
namespace Online{
    void replaceMin(PlayerIt first, PlayerIt last, Player& target) {
    auto heapSize = std::distance(first, last);
    
    if (heapSize == 0) return;

    // Percolate target down from root position
    size_t holeIndex = 0;
    Player tmp = std::move(target);

    while (true) {
        size_t leftChild = 2 * holeIndex + 1;
        size_t rightChild = leftChild + 1;
        size_t smallerChild = leftChild;

        if (leftChild >= static_cast<size_t>(heapSize)) break;

        // Find the smaller of the two children
        if (rightChild < static_cast<size_t>(heapSize) && 
            *(first + rightChild) < *(first + leftChild)) {
            smallerChild = rightChild;
        }

        if (*(first + smallerChild) < tmp) {
            *(first + holeIndex) = std::move(*(first + smallerChild));
            holeIndex = smallerChild;
        } else {
            break;
        }
    }

    // Place target in final position
    *(first + holeIndex) = std::move(tmp);
}
    RankingResult rankIncoming(PlayerStream& stream, const size_t& r){
        RankingResult result;
        std::vector<Player> heap;
        heap.reserve(r);
        size_t count = 0;
    
        // Start timing the sorting/selection portion
        auto start = std::chrono::steady_clock::now();
    
        while (stream.remaining() > 0) {
            Player p = stream.nextPlayer();
            ++count;
    
            if (heap.size() < r) {
                heap.push_back(std::move(p));
                if (heap.size() == r) {
                    std::make_heap(heap.begin(), heap.end(), std::greater<Player>());
                }
            } else if (p > heap.front()) {
                replaceMin(heap.begin(), heap.end(), p);
            }
    
            if (count % r == 0) {
                result.cutoffs_[count] = heap.front().level_;
            }
        }
    
        // Always record the final cutoff, even if not a multiple of r
        if (!heap.empty()) {
            result.cutoffs_[count] = heap.front().level_;
        }
    
        // Sort final top players in ascending order
        std::sort(heap.begin(), heap.end());
    
        auto end = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = end - start;
    
        result.top_ = std::move(heap);
        result.elapsed_ = elapsed.count();
    
        return result;
    }
}