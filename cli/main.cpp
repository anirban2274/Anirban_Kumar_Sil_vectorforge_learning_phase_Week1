#include "VectorEngine.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

class ConsoleSearchLogger : public SearchObserver {
public:
    void on_vector_evaluated(const std::string& id, double distance) override {
        std::cout << "  [Trace] Evaluated ID: " << id << " -> Distance: " << distance << "\n";
    }
};

void print_help() {
    std::cout << "\n=== Mini-VectorForge CLI Commands ===\n"
              << "  INSERT <id> <v1> <v2> ... <vn> : Insert/update a vector\n"
              << "  DELETE <id>                   : Delete a vector by ID\n"
              << "  SEARCH <k> <q1> <q2> ... <qn> : Search top-K closest vectors\n"
              << "  TRACE <k> <q1> <q2> ... <qn>  : Top-K search with step tracing\n"
              << "  METRIC <l2|cosine|dot>        : Change distance metric\n"
              << "  RECOVER                       : Replay WAL log\n"
              << "  INFO                          : Show engine info\n"
              << "  QUIT                          : Exit application\n\n";
}

int main(int argc, char* argv[]) {
    size_t dimension = 3;
    std::string log_path = "operations.log";
    if (argc > 1) {
        try {
            dimension = std::stoul(argv[1]);
        } catch (...) {
            std::cerr << "Invalid dimension argument. Defaulting to 3.\n";
        }
    }
    try {
        VectorEngine engine(dimension, log_path, "l2");
        size_t replayed = engine.recover();
        std::cout << "Mini-VectorForge initialized (Dimension: " << dimension 
                  << ", Active Metric: " << engine.get_metric_name() << ").\n";
        if (replayed > 0) {
            std::cout << "WAL Recovered " << replayed << " log entries. Vectors in index: " 
                      << engine.size() << "\n";
        }
        print_help();
        std::string line;
        while (true) {
            std::cout << "vectorforge> ";
            if (!std::getline(std::cin, line)) break;
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string cmd;
            ss >> cmd;
            for (char &c : cmd) c = static_cast<char>(::toupper(c));
            if (cmd == "QUIT" || cmd == "EXIT") {
                std::cout << "Exiting Mini-VectorForge.\n";
                break;
            } else if (cmd == "INSERT") {
                std::string id;
                if (!(ss >> id)) {
                    std::cout << "Error: Missing vector ID.\n";
                    continue;
                }
                std::vector<double> vec;
                double val;
                while (ss >> val) {
                    vec.push_back(val);
                }
                try {
                    engine.insert(id, vec);
                    std::cout << "Successfully inserted vector '" << id << "'.\n";
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
            } else if (cmd == "DELETE") {
                std::string id;
                if (!(ss >> id)) {
                    std::cout << "Error: Missing vector ID.\n";
                    continue;
                }
                if (engine.remove(id)) {
                    std::cout << "Vector '" << id << "' deleted successfully.\n";
                } else {
                    std::cout << "Error: Vector ID '" << id << "' not found.\n";
                }
            } else if (cmd == "SEARCH" || cmd == "TRACE") {
                size_t k;
                if (!(ss >> k)) {
                    std::cout << "Error: Missing K parameter.\n";
                    continue;
                }
                std::vector<double> query;
                double val;
                while (ss >> val) {
                    query.push_back(val);
                }
                try {
                    ConsoleSearchLogger logger;
                    ConsoleSearchLogger* observer_ptr = (cmd == "TRACE") ? &logger : nullptr;
                    if (cmd == "TRACE") {
                        std::cout << "--- Search Step Trace Begin ---\n";
                    }
                    auto results = engine.search(query, k, observer_ptr);
                    if (cmd == "TRACE") {
                        std::cout << "--- Search Step Trace End ---\n";
                    }
                    std::cout << "Top-" << results.size() << " Results (Metric: " << engine.get_metric_name() << "):\n";
                    std::cout << std::fixed << std::setprecision(6);
                    for (size_t i = 0; i < results.size(); ++i) {
                        std::cout << "  " << (i + 1) << ". ID: " << results[i].first 
                                  << " | Distance: " << results[i].second << "\n";
                    }
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
            } else if (cmd == "METRIC") {
                std::string metric_name;
                if (ss >> metric_name) {
                    try {
                        engine.set_metric(metric_name);
                        std::cout << "Distance metric set to: " << engine.get_metric_name() << "\n";
                    } catch (const std::exception& e) {
                        std::cout << "Error: " << e.what() << "\n";
                    }
                } else {
                    std::cout << "Current metric: " << engine.get_metric_name() << "\n";
                }
            } else if (cmd == "RECOVER") {
                size_t count = engine.recover();
                std::cout << "WAL state recovered. Replayed " << count << " operations. Current index size: " 
                          << engine.size() << "\n";
            } else if (cmd == "INFO") {
                std::cout << "Engine Configuration:\n"
                          << "  Vector Dimension : " << engine.dimension() << "\n"
                          << "  Stored Vectors   : " << engine.size() << "\n"
                          << "  Active Metric    : " << engine.get_metric_name() << "\n";
            } else {
                std::cout << "Unknown command: '" << cmd << "'. Type HELP for commands.\n";
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal Engine Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
