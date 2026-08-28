#include "asyncevent.h"

void from_json(const json& j, AsyncEvent& e) {
    j.at("id").get_to(e.id);

    if (j.contains("parentId") && !j["parentId"].is_null()) {
        e.parentId = j["parentId"].get<std::string>();
    }
    else {
        e.parentId = std::nullopt;
    }

    j.at("type").get_to(e.type);
    j.at("phase").get_to(e.phase);
    j.at("timestamp").get_to(e.timestamp);

    if (j.contains("metadata")) {
        e.metadata = j["metadata"];
    }
}