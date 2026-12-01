#ifndef REGLEJEU_H
#define REGLEJEU_H

class RegleJeu {
    public : virtual bool calculerEtat(bool estVivante, int nbVoisines) const =0;
};



class RegleConway : public RegleJeu{
    public:
    bool calculerEtat(bool estVivante, int nbVoisines) const{
        if (estVivante){
            return nbVoisines == 2 || nbVoisines == 3;
        }
        return nbVoisines == 3;
    }
};
#endif