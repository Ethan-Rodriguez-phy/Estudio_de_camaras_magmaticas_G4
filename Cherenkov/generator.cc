#include "generator.hh"

MyPrimaryGenerator::MyPrimaryGenerator()
{
	fParticleGun = new G4ParticleGun(1); //Crea la pistola de partículas
	
	//-------------------Crea un protón
	G4ParticleTable *particleTable = G4ParticleTable::GetParticleTable(); //Crea la tabla de partículas
	G4ParticleDefinition *particle = particleTable->FindParticle("mu-"); //Particula sin propiedades GENERICA DE G4

//------------------Variables para posición y momentum	
	G4ThreeVector pos(0.,0.,0.); //Posición donde se genera
	G4ThreeVector mom(0.,0.,1.); //Dirección hacía donde se genera
	
//------------------Crea la partícula
	fParticleGun->SetParticlePosition(pos); //Asigna la posición
	fParticleGun->SetParticleMomentumDirection(mom); //Asigna la dirección
	fParticleGun->SetParticleMomentum(500.*GeV); //Asigna el momentum
	//fParticleGun->SetParticleEnergy(512.*keV);
	fParticleGun->SetParticleDefinition(particle); //Crea la partícula
}

MyPrimaryGenerator::~MyPrimaryGenerator()
{
	delete fParticleGun; //Borra la pistola de partículas
}

void MyPrimaryGenerator::GeneratePrimaries(G4Event *anEvent)
{
	G4ParticleDefinition *particle = fParticleGun->GetParticleDefinition(); //Obtenemos la definición
	
	if (particle == G4Geantino::Geantino())
	{
		G4int Z = 27; // N° protones
		G4int A = 60; // N° masa P + N
		G4double charge = 0.*eplus; // Carga electrica
		G4double energy = 0.*keV; //Energía de ionización
		
		//Crea la particula como un Ion
		G4ParticleDefinition *ion = G4IonTable::GetIonTable()->GetIon(Z,A,energy);
		fParticleGun->SetParticleDefinition(ion);
		fParticleGun->SetParticleCharge(charge);	
	}
	
	fParticleGun->GeneratePrimaryVertex(anEvent);//Genera el evento principal
}
