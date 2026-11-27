#include "DistanceMetric.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>

double EuclideanDistance::calculate(const std::vector<double>& a, const std::vector<double>& b) const {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vector dimensions mismatch for Euclidean distance calculation.");
    }
    double sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        double diff = a[i] - b[i];
        sum += diff * diff;
    }
    return std::sqrt(sum);
}

double CosineDistance::calculate(const std::vector<double>& a, const std::vector<double>& b) const {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vector dimensions mismatch for Cosine distance calculation.");
    }
    double dot = 0.0, norm_a = 0.0, norm_b = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        dot += a[i] * b[i];
        norm_a += a[i] * a[i];
        norm_b += b[i] * b[i];
    }
    if (norm_a <= 1e-12 || norm_b <= 1e-12) {
        throw std::invalid_argument("Cosine distance undefined for zero or near-zero norm vectors.");
    }
    double similarity = dot / (std::sqrt(norm_a) * std::sqrt(norm_b));
    similarity = std::max(-1.0, std::min(1.0, similarity));
    return 1.0 - similarity;
}

double DotProductDistance::calculate(const std::vector<double>& a, const std::vector<double>& b) const {
    if (a.size() != b.size()) {
        throw std::invalid_argument("Vector dimensions mismatch for Dot Product calculation.");
    }
    double dot = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        dot += a[i] * b[i];
    }
    return -dot;
}

std::unique_ptr<IDistanceMetric> DistanceMetricFactory::create(const std::string& metric_name) {
    std::string name = metric_name;
    std::transform(name.begin(), name.end(), name.begin(), ::tolower);
    if (name == "l2" || name == "euclidean") {
        return std::make_unique<EuclideanDistance>();
    } else if (name == "cosine") {
        return std::make_unique<CosineDistance>();
    } else if (name == "dot") {
        return std::make_unique<DotProductDistance>();
    }
    throw std::invalid_argument("Unknown metric type: " + metric_name);
}
