#ifndef JSONIO_H
#define JSONIO_H

#include "LibraryIO.h"

/**
 * @file JsonIO.h
 * @brief Native JSON persistence (full round trip).
 * @author Ibrahima DIABY
 */

/**
 * @class JsonIO
 * @brief Concrete Strategy saving and loading a Library as JSON.
 * Round-trip safe thanks to the toJson() / fromJson() pair on every
 * MediaItem subclass.
 */
class JsonIO : public LibraryIO
{
public:
    /**
     * @brief Read a JSON file and rebuild the Library.
     * @param lib  Target library (wiped before loading).
     * @param chemin  Path of the file to read.
     * @return true if the file was read and parsed successfully.
     */
    bool load(Library* lib, const QString& chemin) override;

    /**
     * @brief Write the Library as indented JSON.
     * @param lib  Library to serialise.
     * @param chemin  Destination file path.
     * @return true if the file was written successfully.
     */
    bool save(const Library* lib, const QString& chemin) override;
};

#endif

