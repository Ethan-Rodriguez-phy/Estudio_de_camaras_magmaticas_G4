#ifndef DETECTOR_HH
#define DETECTOR_HH

#include "G4VSensitiveDetector.hh" //Para programar nuestro detector
#include "G4AnalysisManager.hh" // Para las librerias de ROOT
#include "G4RunManager.hh" //Para el run manager
#include "G4SystemOfUnits.hh" 
#include "G4PhysicsFreeVector.hh"

class MySensitiveDetector: public G4VSensitiveDetector 
{
public: 
	MySensitiveDetector(G4String);
	~MySensitiveDetector();
	
private:
	virtual G4bool ProcessHits(G4Step *, G4TouchableHistory *);
	
	G4PhysicsFreeVector *quEff; //Para medir la eficiencia cuantica
};

#endif
