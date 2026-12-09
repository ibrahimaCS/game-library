// headers/JsonIO.h
#ifndef JSONIO_H
#define JSONIO_H

#include "LibraryIO.h"

/**
 * @file JsonIO.h
 * @brief Native JSON persistence (full round trip).
 * @author Ibrahima DIABY
 */
class JsonIO : public LibraryIO
{
public:
    bool charger(Library* lib, const QString& chemin) override;
    bool sauvegarder(const Library* lib, const QString& chemin) override;
};

#endif
