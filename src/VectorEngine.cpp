#include "VectorEngine.h"

VectorEngine::VectorEngine(size_t dimension, const std::string& log_file_path, const std::string& metric_name)
    : store_(dimension),
      metric_(DistanceMetricFactory::create(metric_name)),
      log_manager_(log_file_path) {}

void VectorEngine::insert(const std::string& id, const std::vector<double>& vec) {
    log_manager_.log_insert(id, vec);
    store_.insert_or_update(id, vec);
}

bool VectorEngine::remove(const std::string& id) {
    if (!store_.contains(id)) {
        return false;
    }
    log_manager_.log_delete(id);
    return store_.remove(id);
}

std::vector<SearchEngine::SearchResult> VectorEngine::search(
    const std::vector<double>& query, 
    size_t k, 
    SearchObserver* observer
) const {
    return SearchEngine::search(store_, *metric_, query, k, observer);
}

void VectorEngine::set_metric(const std::string& metric_name) {
    metric_ = DistanceMetricFactory::create(metric_name);
}

std::string VectorEngine::get_metric_name() const {
    return metric_->name();
}

size_t VectorEngine::recover() {
    store_.clear();
    auto records = log_manager_.read_all_records();
    size_t replayed_count = 0;
    for (const auto& rec : records) {
        if (rec.type == OperationType::INSERT) {
            if (rec.vector_data.size() == store_.dimension()) {
                store_.insert_or_update(rec.id, rec.vector_data);
                replayed_count++;
            }
        } else if (rec.type == OperationType::DELETE) {
            store_.remove(rec.id);
            replayed_count++;
        }
    }
    return replayed_count;
}
