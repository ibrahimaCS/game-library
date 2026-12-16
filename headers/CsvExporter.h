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
 * @brief Dumps the library as flat CSV.
 * The hierarchy and the additional contents are dropped on purpose;
 * load() therefore always fails.
 */
class CsvExporter : public LibraryIO
{
public:
    // CSV is write-only on purpose.
    bool load(Library*, const QString&) override {
        return false;
    }

    /**
     * @brief Dump every Game as a flat CSV row (UTF-8, ';' separator).
     * @param lib  Library to export.
     * @param chemin  Destination file path.
     * @return true if the file was written successfully.
     */
    bool save(const Library* lib, const QString& chemin) override;
};

#endif
