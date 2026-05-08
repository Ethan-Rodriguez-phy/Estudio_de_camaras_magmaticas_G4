#ifndef PHYSICS_HH
#define PHYSICS_HH

#include "G4VModularPhysicsList.hh" //Para importar solo la física que nos interesa
#include "G4EmStandardPhysics.hh" //Para importar interacciones electromagneticas
#include "G4OpticalPhysics.hh" //Para importar fotones ópticos
#include "G4DecayPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"


class MyPhysicsList : public G4VModularPhysicsList
{
public:
	MyPhysicsList(); //Constructor
	~MyPhysicsList(); //Destructor
};	

#endif
