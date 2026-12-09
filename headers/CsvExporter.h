// headers/CsvExporter.h
#ifndef CSVEXPORTER_H
#define CSVEXPORTER_H

#include "LibraryIO.h"

/**
 * @file CsvExporter.h
 * @brief Flat CSV export for spreadsheet tools (write-only).
 * @author Ibrahima DIABY
 */

/**
 * @class CsvExporter
 * @brief Lossy CSV output. No hierarchy, no mods - load() always fails.
 */
class CsvExporter : public LibraryIO
{
public:
    /// CSV is write-only on purpose.
    bool charger(Library*, const QString&) override { return false; }

    bool sauvegarder(const Library* lib, const QString& chemin) override;
};

#endif
