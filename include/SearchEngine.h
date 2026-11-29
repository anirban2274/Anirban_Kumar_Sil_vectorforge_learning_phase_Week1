#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include "VectorStore.h"
#include "DistanceMetric.h"
#include <vector>
#include <string>
#include <utility>
#include <cstddef>

class SearchObserver {
public:
    virtual ~SearchObserver() = default;
    virtual void on_vector_evaluated(const std::string& id, double distance) = 0;
};

class SearchEngine {
public:
    using SearchResult = std::pair<std::string, double>;

    static std::vector<SearchResult> search(
        const VectorStore& store,
        const IDistanceMetric& metric,
        const std::vector<double>& query_vector,
        size_t k,
        SearchObserver* observer = nullptr
    );
};

#endif // SEARCH_ENGINE_H
