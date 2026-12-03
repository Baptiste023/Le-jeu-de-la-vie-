#pragma once
#include "EtatCellule.h"

class EtatMort : public EtatCellule {
public:
    bool estVivante() const override;
    static EtatCellule* instance();

    EtatMort(const EtatMort&) = delete;
    EtatMort& operator=(const EtatMort&) = delete;
private:
    EtatMort() = default;
};
