#include "csv.h"

#include <chrono>
#include <format>
#include <fstream>

// Pone el texto entre comillas y duplica las comillas que tenga adentro,
// así las comas, saltos de línea y comillas no rompen el CSV (RFC 4180)
static std::string quote(const std::string &text) {
    std::string result = "\"";

    for (char c : text) {
        if (c == '"') {
            result += "\"\"";
        } else {
            result += c;
        }
    }

    result += "\"";
    return result;
}

static std::string format_date(std::chrono::system_clock::time_point date) {
    // hora local, igual que en la UI
    const std::chrono::zoned_time local{
        std::chrono::current_zone(),
        std::chrono::floor<std::chrono::seconds>(date)};

    return std::format("{:%Y-%m-%d}", local);
}

std::string csv_header() {
    return "titulo,descripcion,fecha,is_completed";
}

std::string csv_row(const Tarea &tarea) {
    std::string row = quote(tarea.get_title());

    row += ",";
    if (tarea.get_description().has_value()) {
        row += quote(tarea.get_description().value());
    }

    row += ",";
    if (tarea.get_date().has_value()) {
        row += format_date(tarea.get_date().value());
    }

    row += ",";
    row += tarea.get_is_completed() ? "true" : "false";

    return row;
}

CsvError export_csv(const std::vector<Tarea> &tareas,
                    const std::filesystem::path &path) {
    std::ofstream file(path, std::ios::binary);

    if (!file.is_open()) {
        return CsvError::CantOpenFile;
    }

    // RFC 4180 usa \r\n como fin de línea
    file << csv_header() << "\r\n";

    for (const auto &tarea : tareas) {
        file << csv_row(tarea) << "\r\n";
    }

    if (!file.good()) {
        return CsvError::WriteFailed;
    }

    return CsvError::Ok;
}
