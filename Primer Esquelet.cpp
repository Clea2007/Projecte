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
    int getId();
    int getPlacesDisponibles();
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

    string getPaisOrigen();
    string getPaisDesti();
    string getCiutatOrigen();
    string getCiutatDesti();
    string getData();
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

    string getNom();
    string getPais();
    string getCiutat();
    int getCapacitat();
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
