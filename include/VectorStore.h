#ifndef VECTOR_STORE_H
#define VECTOR_STORE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
#include <cstddef>

class VectorStore {
private:
    std::size_t dimension_;
    std::unordered_map<std::string, std::vector<double>> store_;

public:
    explicit VectorStore(std::size_t dimension);

    bool insert_or_update(const std::string& id, const std::vector<double>& vec);
    bool remove(const std::string& id);
    bool contains(const std::string& id) const;
    std::optional<std::vector<double>> get(const std::string& id) const;
    const std::unordered_map<std::string, std::vector<double>>& get_all() const;
    void clear();
    std::size_t size() const;
    std::size_t dimension() const;
};

#endif // VECTOR_STORE_H
