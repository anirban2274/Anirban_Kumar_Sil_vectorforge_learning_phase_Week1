#include "SearchEngine.h"
#include <algorithm>
#include <stdexcept>

std::vector<SearchEngine::SearchResult> SearchEngine::search(
    const VectorStore& store,
    const IDistanceMetric& metric,
    const std::vector<double>& query_vector,
    size_t k,
    SearchObserver* observer
) {
    if (query_vector.size() != store.dimension()) {
        throw std::invalid_argument("Query vector dimension mismatch. Engine dimension: " + 
                                   std::to_string(store.dimension()) + ", Query: " + 
                                   std::to_string(query_vector.size()));
    }
    if (k == 0 || store.size() == 0) {
        return {};
    }
    std::vector<SearchResult> results;
    results.reserve(store.size());
    const auto& vectors = store.get_all();
    for (const auto& [id, vec] : vectors) {
        double dist = metric.calculate(query_vector, vec);
        if (observer) {
            observer->on_vector_evaluated(id, dist);
        }
        results.emplace_back(id, dist);
    }
    size_t effective_k = std::min(k, results.size());
    std::partial_sort(
        results.begin(),
        results.begin() + effective_k,
        results.end(),
        [](const SearchResult& a, const SearchResult& b) {
            if (a.second != b.second) {
                return a.second < b.second;
            }
            return a.first < b.first;
        }
    );
    results.resize(effective_k);
    return results;
}
