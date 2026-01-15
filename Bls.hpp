#pragma once

#include "Component.hpp"

#include <unordered_map>
#include <string>

using json = nlohmann::ordered_json;

class Bls : public mpp::Component<Bls>
{
public:
    explicit Bls(int sba);

    void apply_snapshot(const json& j);
    void on_message(const json&) {}   // BLS is pull-only
    void on_parse_error(const json::parse_error& e);
    void on_unknown_parse_error();

protected:
    const char* component_name() const override { return "BLS"; }

private:
    std::unordered_map<std::string, bool> beliefs_;
    bool debug_ = true;

    void handle_commit(const json& belief);
    void handle_get();
};
