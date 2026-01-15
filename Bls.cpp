#include "Bls.hpp"

#include <iostream>

// -----------------------------------------------------------------------------
// Construction
// -----------------------------------------------------------------------------
Bls::Bls(int sba)
    : mpp::Component<Bls>(sba)
{
}

// -----------------------------------------------------------------------------
// Snapshot / Message Handling
// -----------------------------------------------------------------------------
void Bls::apply_snapshot(const json& j)
{
    if (!j.is_object())
        return;

    // ---- BELIEF COMMIT ----
    if (j.contains("belief")) {
        handle_commit(j["belief"]);
        return;
    }

    // ---- READ SNAPSHOT ----
    if (j.contains("verb") &&
        j["verb"] == "GET" &&
        j.value("resource", "") == "beliefs")
    {
        handle_get();
        return;
    }
}

void Bls::handle_commit(const json& belief)
{
    if (!belief.contains("subject") || !belief.contains("polarity"))
        return;

    const std::string subject = belief["subject"];
    const bool polarity = belief["polarity"];

    beliefs_[subject] = polarity;

    if (debug_) {
        std::cerr << "[BLS] commit " << subject
                  << " = " << polarity << std::endl;
    }
}

void Bls::handle_get()
{
    json reply;
    reply["beliefs"] = json::object();

    for (const auto& [subject, polarity] : beliefs_) {
        reply["beliefs"][subject] = polarity;
    }

    reply_json(reply);
}

// -----------------------------------------------------------------------------
// Errors
// -----------------------------------------------------------------------------
void Bls::on_parse_error(const json::parse_error& e)
{
    std::cerr << "[BLS parse error] " << e.what() << std::endl;
}

void Bls::on_unknown_parse_error()
{
    std::cerr << "[BLS parse error] unknown error" << std::endl;
}
