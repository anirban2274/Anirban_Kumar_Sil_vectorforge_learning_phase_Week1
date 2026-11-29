#ifndef LOG_MANAGER_H
#define LOG_MANAGER_H

#include <string>
#include <vector>
#include <fstream>
#include <cstdint>

enum class OperationType {
    INSERT,
    DELETE
};

struct LogRecord {
    uint64_t sequence_number;
    OperationType type;
    std::string id;
    std::vector<double> vector_data;
};

class LogManager {
private:
    std::string log_file_path_;
    std::ofstream log_stream_;
    uint64_t current_seq_num_{0};

public:
    explicit LogManager(const std::string& log_file_path);
    ~LogManager();

    LogManager(const LogManager&) = delete;
    LogManager& operator=(const LogManager&) = delete;

    LogManager(LogManager&&) noexcept = default;
    LogManager& operator=(LogManager&&) noexcept = default;

    void log_insert(const std::string& id, const std::vector<double>& vec);
    void log_delete(const std::string& id);
    std::vector<LogRecord> read_all_records();
    void truncate_and_reset();
    uint64_t get_current_seq_num() const;
};

#endif // LOG_MANAGER_H
