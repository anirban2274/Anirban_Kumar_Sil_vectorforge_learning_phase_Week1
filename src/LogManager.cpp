#include "LogManager.h"
#include <sstream>
#include <stdexcept>

LogManager::LogManager(const std::string& log_file_path)
    : log_file_path_(log_file_path) {
    auto existing_records = read_all_records();
    if (!existing_records.empty()) {
        current_seq_num_ = existing_records.back().sequence_number;
    }
    log_stream_.open(log_file_path_, std::ios::app);
    if (!log_stream_.is_open()) {
        throw std::runtime_error("Failed to open log file for writing: " + log_file_path_);
    }
}

LogManager::~LogManager() {
    if (log_stream_.is_open()) {
        log_stream_.flush();
        log_stream_.close();
    }
}

void LogManager::log_insert(const std::string& id, const std::vector<double>& vec) {
    current_seq_num_++;
    log_stream_ << "SEQ " << current_seq_num_ << " INSERT " << id << " " << vec.size();
    for (double val : vec) {
        log_stream_ << " " << val;
    }
    log_stream_ << "\n";
    log_stream_.flush();
}

void LogManager::log_delete(const std::string& id) {
    current_seq_num_++;
    log_stream_ << "SEQ " << current_seq_num_ << " DELETE " << id << "\n";
    log_stream_.flush();
}

std::vector<LogRecord> LogManager::read_all_records() {
    std::vector<LogRecord> records;
    std::ifstream in(log_file_path_);
    if (!in.is_open()) {
        return records;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string tag, op_type_str;
        uint64_t seq;
        if (!(ss >> tag >> seq >> op_type_str) || tag != "SEQ") {
            continue;
        }
        LogRecord rec;
        rec.sequence_number = seq;
        rec.id = "";
        if (op_type_str == "INSERT") {
            rec.type = OperationType::INSERT;
            size_t dim = 0;
            if (ss >> rec.id >> dim) {
                rec.vector_data.resize(dim);
                for (size_t i = 0; i < dim; ++i) {
                    ss >> rec.vector_data[i];
                }
                records.push_back(rec);
            }
        } else if (op_type_str == "DELETE") {
            rec.type = OperationType::DELETE;
            if (ss >> rec.id) {
                records.push_back(rec);
            }
        }
    }
    return records;
}

void LogManager::truncate_and_reset() {
    if (log_stream_.is_open()) {
        log_stream_.close();
    }
    std::ofstream trunc_stream(log_file_path_, std::ios::trunc);
    trunc_stream.close();
    current_seq_num_ = 0;
    log_stream_.open(log_file_path_, std::ios::app);
}

uint64_t LogManager::get_current_seq_num() const {
    return current_seq_num_;
}
