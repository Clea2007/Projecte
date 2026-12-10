#include <iostream>
#include <vector>
#include <string>

using namespace std;

class ServeiViatge {

protected:
    int idServei;
    double preuBase;
    int placesDisponibles;

public:
    ServeiViatge(int id, double preu, int places);

    virtual ~ServeiViatge();

    int getId() {

        return idServei;
    }
    
    int getPlacesDisponibles() {
    
        return placesDisponibles;
    }

    bool reservarPlaces(int q);
    void alliberarPlaces(int q);
    virtual double calcularPreu(int persones, int nits) = 0;

};


class Vol : public ServeiViatge {

private:

    string ciutatOrigen;
    string paisOrigen;
    string ciutatDesti;
    string paisDesti;
    string data;
    string hora;
    double taxesAeroportuaries;

public:

    Vol(int id, double preu, int places, string origen, string paisOrigen, string desti, string paisDesti, string data, string hora, double taxes);

    string getPaisOrigen() {

        return paisOrigen;
    }

    string getPaisDesti() {

        return paisDesti;
    }

    string getCiutatOrigen() {

        return ciutatOrigen;
    }

    string getCiutatDesti() {

        return ciutatDesti;
    }

    string getData() {

        return data;
    }


    double calcularPreu(int persones, int nits) override;

};


class Allotjament : public ServeiViatge {

protected:

    string nom;
    string pais;
    string ciutat;
    int capacitat;

public:

    Allotjament(int id, double preu, int places, string nom, string pais, string ciutat, int capacitat);

    string getNom() {

        return nom;
    }

    string getPais() {

        return pais;
    }

    string getCiutat() {

        return ciutat;
    }

    int getCapacitat() {

        return capacitat;
    }


    double calcularPreu(int persones, int nits) override = 0;

};


class Hotel : public Allotjament {

private:

    int estrelles;

public:

    Hotel(int id, double preu, int places, string nom, string pais, string ciutat, int capacitat, int estrelles);

    double calcularPreu(int persones, int nits) override;

};


class Apartament : public Allotjament {

private:

    int nombreHabitacions;

public:

    Apartament(int id, double preu, int places, string nom, string pais, string ciutat, int capacitat, int habitacions);

    double calcularPreu(int persones, int nits) override;

};


class Reserva {

private:

    int idReserva;
    int idVolAnada;
    int idVolTornada;
    int idAllotjament;
    int numPassatgers;
    int numNits;
    double PreuTotal;

public:

    Reserva(int id, int anada, int tornada, int allotjament, int passatgers, int nits);

    bool validarCoherencia(Vol& i, Vol& j, Allotjament& v);
    double calcularPreuTotal(Vol& i, Vol& j, Allotjament& v);
    void confirmar();
    void cancelar();
    double getPreuTotal();

};


class SistemaReserves {

private:

    vector<ServeiViatge*> serveis;
    vector<Reserva> reserves;

public:

    SistemaReserves();
    ~SistemaReserves();

    vector<Vol*> generarVols(string origen, string desti, string data, int passatgers);

    vector<Allotjament*> cercarAllotjaments(string pais, string entrada, string sortida, int hostes);

    bool crearReserva(int anada, int tornada, int allotjament, int passatgers);
    void llistarReserves();
    bool cancelLarReserva(int id);
    void afegirServei(ServeiViatge* s);
    void carregarDades();
    void guardarDades();

};


int main() {


    return 0;
}
