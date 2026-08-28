#pragma once
#include <string>
#include <optional>
#include <unordered_map>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct AsyncEvent {
    std::string id;
    std::optional<std::string> parentId;
    std::string type;
    std::string phase;
    double timestamp;
    json metadata;
};

void from_json(const json& j, AsyncEvent& e);