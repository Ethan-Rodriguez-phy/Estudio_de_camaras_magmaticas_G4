#include "physics.hh"

MyPhysicsList::MyPhysicsList()
{
	RegisterPhysics (new G4EmStandardPhysics());//Interacciones electromagneticas
	RegisterPhysics (new G4OpticalPhysics()); //Fotones ópticos
	//Añadí las siguientes dos mientras comprobaba algo para el centellador
	RegisterPhysics (new G4DecayPhysics()); //Decaimientos
	RegisterPhysics (new G4RadioactiveDecayPhysics()); //Decaimientos Radioactivos
}

MyPhysicsList::~MyPhysicsList()
{}
