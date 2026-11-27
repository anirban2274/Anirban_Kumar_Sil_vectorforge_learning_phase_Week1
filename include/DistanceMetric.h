#ifndef DISTANCE_METRIC_H
#define DISTANCE_METRIC_H

#include <vector>
#include <string>
#include <memory>

class IDistanceMetric {
public:
    virtual ~IDistanceMetric() = default;
    virtual double calculate(const std::vector<double>& a, const std::vector<double>& b) const = 0;
    virtual std::string name() const = 0;
};

class EuclideanDistance : public IDistanceMetric {
public:
    double calculate(const std::vector<double>& a, const std::vector<double>& b) const override;
    std::string name() const override { return "l2"; }
};

class CosineDistance : public IDistanceMetric {
public:
    double calculate(const std::vector<double>& a, const std::vector<double>& b) const override;
    std::string name() const override { return "cosine"; }
};

class DotProductDistance : public IDistanceMetric {
public:
    double calculate(const std::vector<double>& a, const std::vector<double>& b) const override;
    std::string name() const override { return "dot"; }
};

class DistanceMetricFactory {
public:
    static std::unique_ptr<IDistanceMetric> create(const std::string& metric_name);
};

#endif // DISTANCE_METRIC_H
