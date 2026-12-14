#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include <cpr/cpr.h>
#include <Eigen/Dense>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Task {
public:
    int identifier;
    int size;
    Eigen::MatrixXd a;
    Eigen::VectorXd b;
    Eigen::VectorXd x;
    double time;


    Task(int size, int identifier = 0)
        : identifier(identifier),
          size(size),
          a(Eigen::MatrixXd::Random(size, size)),
          b(Eigen::VectorXd::Random(size)),
          x(Eigen::VectorXd::Zero(size)),
          time(0.0) {}

  
    Task(const json& j) {
        identifier = j.at("identifier").get<int>();
        size = j.at("size").get<int>();

        a.resize(size, size);
        const auto& a_json = j.at("a");
        for (int i = 0; i < size; ++i) {
            for (int col = 0; col < size; ++col) {
                a(i, col) = a_json[i][col].get<double>();
            }
        }

        b.resize(size);
        const auto& b_json = j.at("b");
        for (int i = 0; i < size; ++i) {
            b(i) = b_json[i].get<double>();
        }

        x = Eigen::VectorXd::Zero(size);
        if (j.contains("x")) {
            const auto& x_json = j.at("x");
            for (int i = 0; i < size; ++i) {
                x(i) = x_json[i].get<double>();
            }
        }

        time = j.value("time", 0.0);
    }

    // résolution 
    void work() {
        auto start = std::chrono::high_resolution_clock::now();
        x = a.partialPivLu().solve(b);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> diff = end - start;
        time = diff.count();
    }

    // sérialisation 
    json to_json() const {
        std::vector<std::vector<double>> a_vec(size, std::vector<double>(size));
        for (int i = 0; i < size; ++i) {
            for (int col = 0; col < size; ++col) {
                a_vec[i][col] = a(i, col);
            }
        }

        std::vector<double> b_vec(size);
        std::vector<double> x_vec(size);
        for (int i = 0; i < size; ++i) {
            b_vec[i] = b(i);
            x_vec[i] = x(i);
        }

        return json{
            {"identifier", identifier},
            {"size", size},
            {"a", a_vec},
            {"b", b_vec},
            {"x", x_vec},
            {"time", time}
        };
    }
};

int main() {
    const std::string url = "http://localhost:8000";

    while (true) {
        cpr::Response r = cpr::Get(cpr::Url{url});
        if (r.status_code != 200 || r.text.empty()) {
            std::cerr << "En attente de tache ou erreur HTTP (" << r.status_code << ")..." << std::endl;
            break;
        }

        json j_in = json::parse(r.text);
        Task t(j_in);
        std::cout << "Solving task " << t.identifier << " (size=" << t.size << ")..." << std::endl;

        t.work();

        cpr::Response post_r = cpr::Post(
            cpr::Url{url},
            cpr::Body{t.to_json().dump()},
            cpr::Header{{"Content-Type", "application/json"}}
        );
        std::cout << "Task " << t.identifier << " solved in " << t.time << "s (HTTP " << post_r.status_code << ")" << std::endl;
    }

    return 0;
}
