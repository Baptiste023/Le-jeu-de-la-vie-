#pragma once
#include "EtatCellule.h"

class EtatVivant : public EtatCellule {
public:
    bool estVivante() const override;
    static EtatCellule* instance();

    EtatVivant(const EtatVivant&) = delete;
    EtatVivant& operator=(const EtatVivant&) = delete;
private:
    EtatVivant() = default;
};
