#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 1. Classe Base: ServeiViatge

class ServeiViatge {
protected:
    int idServei;
    double preuBase;
    int placesDisponibles;

public:
    ServeiViatge(int id, double preu, int places)
        : idServei(id), preuBase(preu), placesDisponibles(places) {}

    virtual ~ServeiViatge() = default;

    int getId() const { return idServei; }
    int getPlacesDisponibles() const { return placesDisponibles; }

    bool reservarPlaces(int q) {
        if (q <= placesDisponibles) {
            placesDisponibles -= q;
            return true;
        }
        return false;
    }

    void alliberarPlaces(int q) {
        placesDisponibles += q;
    }

    virtual double calcularPreu(int persones, int nits) const = 0;
};

// 2. Classe Vol (Hereda de ServeiViatge)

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
    Vol(int id, double preu, int places, const string& origen,
        const string& paisOrigen, const string& desti,
        const string& paisDesti, const string& data,
        const string& hora, double taxes)
        : ServeiViatge(id, preu, places), ciutatOrigen(origen),
        paisOrigen(paisOrigen), ciutatDesti(desti), paisDesti(paisDesti),
        data(data), hora(hora), taxesAeroportuaries(taxes) {}

    string getPaisOrigen() const { return paisOrigen; }
    string getPaisDesti() const { return paisDesti; }
    string getCiutatOrigen() const { return ciutatOrigen; }
    string getCiutatDesti() const { return ciutatDesti; }
    string getData() const { return data; }

    double calcularPreu(int persones, int nits) const override {
        return 0.0;
    }
};

// 3. Classe Allotjament (Hereda de ServeiViatge)

class Allotjament : public ServeiViatge {
protected:
    string nom;
    string pais;
    string ciutat;
    int capacitat;

public:
    Allotjament(int id, double preu, int places, const string& nom,
        const string& pais, const string& ciutat, int capacitat)
        : ServeiViatge(id, preu, places), nom(nom), pais(pais),
        ciutat(ciutat), capacitat(capacitat) {}

    virtual ~Allotjament() = default;

    string getNom() const { return nom; }
    string getPais() const { return pais; }
    string getCiutat() const { return ciutat; }
    int getCapacitat() const { return capacitat; }

    virtual double calcularPreu(int persones, int nits) const override = 0;
};

// 4. Classe Hotel (Hereda d'Allotjament)

class Hotel : public Allotjament {
private:
    int estrelles;

public:
    Hotel(int id, double preu, int places, const string& nom,
        const string& pais, const string& ciutat, int capacitat,
        int estrelles)
        : Allotjament(id, preu, places, nom, pais, ciutat, capacitat),
        estrelles(estrelles) {}

    double calcularPreu(int persones, int nits) const override {
        return 0.0;
    }
};

// 5. Classe Apartament (Hereda d'Allotjament)

class Apartament : public Allotjament {
private:
    int nombreHabitacions;

public:
    Apartament(int id, double preu, int places, const string& nom,
        const string& pais, const string& ciutat, int capacitat,
        int habitacions)
        : Allotjament(id, preu, places, nom, pais, ciutat, capacitat),
        nombreHabitacions(habitacions) {}

    double calcularPreu(int persones, int nits) const override {
        return 0.0;
    }
};

// 6. Classe Reserva

class Reserva {
private:
    int idReserva;
    int idVolAnada;
    int idVolTornada;
    int idAllotjament;
    int numPassatgers;
    int numNits;
    double preuTotal;

public:
    Reserva(int id, int anada, int tornada, int allotjament,
        int passatgers, int nits)
        : idReserva(id), idVolAnada(anada), idVolTornada(tornada),
        idAllotjament(allotjament), numPassatgers(passatgers),
        numNits(nits), preuTotal(0.0) {}

    bool validarCoherencia(const Vol& i, const Vol& j, const Allotjament& v) const {

        return false;
    }

    double calcularPreuTotal(const Vol& i, const Vol& j, const Allotjament& v) {
        return preuTotal;
    }

    void confirmar() {}

    void cancelar() {}

    double getPreuTotal() const { return preuTotal; }
};

// 7. Classe SistemaReserves

class SistemaReserves {
private:
    vector<ServeiViatge*> serveis;
    vector<Reserva> reserves;

public:
    SistemaReserves() = default;

    ~SistemaReserves() {
        for (ServeiViatge* s : serveis) {
            delete s;
        }
        serveis.clear();
    }

    vector<Vol*> generarVols(const string& origen, const string& desti,
        const string& data, int passatgers) {
        return {};
    }

    vector<Allotjament*> cercarAllotjaments(const string& pais, const string& entrada,
        const string& sortida, int hostes) {
        return {};
    }

    bool crearReserva(int anada, int tornada, int allotjament, int passatgers) {
        return false;
    }

    void llistarReserves() const {}

    bool cancelarReserva(int id) {
        return false;
    }

    void afegirServei(ServeiViatge* s) {
        if (s != nullptr) {
            serveis.push_back(s);
        }
    }

    void carregarDades() {}

    void guardarDades() const {}
};

// 8. Funció Principal (main)

int main() {
    SistemaReserves sistema;

    sistema.carregarDades();
    sistema.llistarReserves();

    return 0;
}
