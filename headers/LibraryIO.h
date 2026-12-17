#ifndef LIBRARYIO_H
#define LIBRARYIO_H

#include <QString>

class Library;

/**
 * @file LibraryIO.h
 * @brief Abstract persistence strategy for a Library.
 * @author Ibrahima DIABY & Jean François Ngor SAGNE
 */

/**
 * @class LibraryIO
 * @brief Interface for any backend that writes a Library to disk.
 * Co-written in Phase 1 as a pure interface (no .cpp). Only save() is
 * part of the contract: loading is specific to formats that support it
 * (JsonIO adds its own load()), and CSV is write-only on purpose.
 */
class LibraryIO
{
public:
    virtual ~LibraryIO() = default;

    /**
     * @brief Write the Library to a file.
     * @param lib  Library to serialise.
     * @param chemin  Destination file path.
     * @return true on success, false on I/O error.
     */
    virtual bool save(const Library* lib, const QString& chemin) = 0;
};

#endif
