#pragma once

#include "tarea.h"

#include <filesystem>
#include <string>
#include <vector>

// Exportar tareas a CSV (issue #36)
//
// Columnas: titulo,descripcion,fecha,is_completed
//
// Valores nulos: CSV no tiene una forma estándar de representar null, así
// que se usa la misma convención que PostgreSQL:
//   - un campo vacío SIN comillas  -> null      ej: "Tarea",,,false
//   - un campo vacío CON comillas  -> ""        ej: "Tarea","",,false
// Por eso los textos (título y descripción) siempre van entre comillas.
//
// La fecha se exporta como YYYY-MM-DD (hora local) y is_completed como
// true/false.

enum class CsvError {
    Ok,
    CantOpenFile,
    WriteFailed,
};

std::string csv_header();
std::string csv_row(const Tarea &tarea);

CsvError export_csv(const std::vector<Tarea> &tareas,
                    const std::filesystem::path &path);
