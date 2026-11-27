#include "VectorStore.h"
#include <stdexcept>

VectorStore::VectorStore(std::size_t dimension) : dimension_(dimension) {
    if (dimension == 0) {
        throw std::invalid_argument("Vector store dimension must be greater than 0.");
    }
}

bool VectorStore::insert_or_update(const std::string& id, const std::vector<double>& vec) {
    if (vec.size() != dimension_) {
        throw std::invalid_argument("Vector dimension mismatch. Expected: " + 
                                   std::to_string(dimension_) + ", got: " + std::to_string(vec.size()));
    }
    bool is_update = store_.find(id) != store_.end();
    store_[id] = vec;
    return is_update;
}

bool VectorStore::remove(const std::string& id) {
    return store_.erase(id) > 0;
}

bool VectorStore::contains(const std::string& id) const {
    return store_.find(id) != store_.end();
}

std::optional<std::vector<double>> VectorStore::get(const std::string& id) const {
    auto it = store_.find(id);
    if (it != store_.end()) {
        return it->second;
    }
    return std::nullopt;
}

const std::unordered_map<std::string, std::vector<double>>& VectorStore::get_all() const {
    return store_;
}

void VectorStore::clear() {
    store_.clear();
}

std::size_t VectorStore::size() const {
    return store_.size();
}

std::size_t VectorStore::dimension() const {
    return dimension_;
}
