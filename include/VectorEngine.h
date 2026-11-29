#ifndef VECTOR_ENGINE_H
#define VECTOR_ENGINE_H

#include "VectorStore.h"
#include "DistanceMetric.h"
#include "LogManager.h"
#include "SearchEngine.h"
#include <memory>
#include <string>
#include <vector>

class VectorEngine {
private:
    VectorStore store_;
    std::unique_ptr<IDistanceMetric> metric_;
    LogManager log_manager_;

public:
    VectorEngine(size_t dimension, const std::string& log_file_path, const std::string& metric_name = "l2");

    VectorEngine(const VectorEngine&) = delete;
    VectorEngine& operator=(const VectorEngine&) = delete;

    void insert(const std::string& id, const std::vector<double>& vec);
    bool remove(const std::string& id);
    
    std::vector<SearchEngine::SearchResult> search(
        const std::vector<double>& query, 
        size_t k, 
        SearchObserver* observer = nullptr
    ) const;

    void set_metric(const std::string& metric_name);
    std::string get_metric_name() const;
    size_t recover();
    
    const VectorStore& get_store() const { return store_; }
    size_t dimension() const { return store_.dimension(); }
    size_t size() const { return store_.size(); }
};

#endif // VECTOR_ENGINE_H
