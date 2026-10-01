#pragma once

#include <string>
#include <vector>
#include <forward_list>
#include <utility>
#include <functional>

// un mot et son nombre d'occurrences
using WordCount = std::pair<std::string, int>;

// Table de hash dédiée au comptage : associe à chaque mot son nombre d'occurrences.
class FreqMap {
public:
    // Un bucket est une liste simplement chaînée de (mot, compteur).
    using Bucket = std::forward_list<WordCount>;
    
    // TODO : constructeur prenant le nombre de buckets
    FreqMap(size_t nbbucket){
        buckets = vector<Bucket>(nbbucket);
        nbEntry=0
    }

    // TODO : size_t size() const
    size_t size() const{
        return this.nbEntry

    }

    // TODO : void incrementFrequency(const std::string& word)
    void incrementFrequency(const std::string& word) {
        size_t h = std::hash<std::string>{}(word);
        size_t idx = h % buckets.size();

        // Parcours unique du bucket pour chercher le mot
        for (auto& entry : buckets[idx]) {
            if (entry.first == word) {
                entry.second++;
                return; // Trouvé et incrémenté, on sort
            }
        }
        buckets[idx].emplace_front(word, 1);
            nbEntry++;
    }
    // TODO : std::vector<WordCount> toKeyValuePairs() const

    // TODO (bonus) : void grow()

private:
    // TODO : les buckets, et le nombre d'entrées
    std::vector<Bucket> buckets;
    size_t nbEntry;
};
