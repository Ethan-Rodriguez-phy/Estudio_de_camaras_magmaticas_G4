#ifndef CONSTRUCTION_HH //Revisa si ya se creó algo etiquetado como CONSTRUCTION_HH
#define CONSTRUCTION_HH //Lo define si no lo está

#include "G4VUserDetectorConstruction.hh" //Para construir la función del detector
#include "G4VPhysicalVolume.hh" //Crear el detector
#include "G4LogicalVolume.hh" // Para rellenar el detector
#include "G4Box.hh" //Crea un volumen cubico
#include "G4PVPlacement.hh" //Para colocar el volumen en el mundo
#include "G4NistManager.hh" //Para acceder a los materiales definidos en Geant4
#include "G4SystemOfUnits.hh" //Permite cambiar de unidades de medida
#include "G4Tubs.hh" //Para el detector cilindrico

#include "detector.hh" //Archivo con el detector

#include "G4GenericMessenger.hh" //Para mensajes genericos
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4GeometryManager.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"


////////////////////////////////////////////////////////////////////////////////
////////////////////////DEFIMOS LA CLASE////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class MyDetectorConstruction: public G4VUserDetectorConstruction 
{
public:
	MyDetectorConstruction(); //Constructor: da los primeros valores a las variables
	~MyDetectorConstruction(); //Destructor: Cierra la función y libera ram
	
	G4LogicalVolume *GetScoringVolume() const {return fScoringVolume;}
	
	virtual G4VPhysicalVolume *Construct(); 
	
// Ahora personalizamos nuestra version de G4LogicalVolume para llamarla más tarde durante la construcción de los detectores
private:
	//Definimos variables que usamos en .cc para salvar memoria
	//Para cambiar el n de detectores-----------------------------
	G4int nCols, nRows;
	
	G4double xWorld, yWorld, zWorld;
	G4double xMargen, yMargen, zMargen;
	G4double xLim, yLim, zLim;
	
	G4bool isCherenkov, isCherenkovWater, isScintillator;
	
	//Para crear los objetos--------------------------------------
	G4Box *solidWorld, *solidRadiator, *solidDetector;
	G4Box *solidScintillator;
	
	G4LogicalVolume *logicWorld, *logicRadiator, *logicDetector;
	G4LogicalVolume *logicScintillator;
	
	G4VPhysicalVolume *physWorld, *physRadiator, *physDetector;
	G4VPhysicalVolume *physScintillator;
	
	//Para crear los materiales--------------------------------------
	G4Material *SiO2, *H2O, *Aerogel, *worldMat, *NaI, *water;
	
	G4Element *C, *Na, *I;
	
	//Para crear mensajes personalizados--------------------------
	G4GenericMessenger *fMessenger;
	
	void DefineMaterials();
	
	void ConstructCherenkov();
	void ConstructCherenkovWater();
	void ConstructScintillator();
	
	virtual void ConstructSDandField(); //Para describir campos y detectores sensibles
	
	G4LogicalVolume *fScoringVolume;
	
	G4OpticalSurface *mirrorSurface;
	
	
};

#endif
