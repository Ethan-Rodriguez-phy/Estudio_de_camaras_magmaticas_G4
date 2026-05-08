#ifndef GENERATOR_HH
#define GENERATOR_HH

#include "G4VUserPrimaryGeneratorAction.hh" //Permite generar las partículas

#include "G4ParticleGun.hh" //Permite disparar las partículas
#include "G4SystemOfUnits.hh"
#include "G4ParticleTable.hh" //Permite elegir la partícula a generar
#include "G4Geantino.hh"
#include "G4IonTable.hh"
class MyPrimaryGenerator: public G4VUserPrimaryGeneratorAction
{
public:
	MyPrimaryGenerator();
	~MyPrimaryGenerator();

	virtual void GeneratePrimaries(G4Event*);
	
private: //Evita que otras funciones lo puedan sobreescribir
	G4ParticleGun *fParticleGun;
};

#endif
