#include "detector.hh"
#include "G4PhysicalConstants.hh"

//Permite construir el detector sensible
MySensitiveDetector::MySensitiveDetector(G4String name) : G4VSensitiveDetector(name)
{
	quEff = new G4PhysicsFreeVector(); //Almacena la eficiencia cuantica
	
	//Leer el archivo con la información de la eficiencia cuantica
	std::ifstream datafile;
	datafile.open("eff.dat");
	while(1)
	{
		G4double wlen, queff;
		
		datafile >> wlen >> queff;
		
		if(datafile.eof())
			break;
			
		G4cout << wlen << " " << queff << G4endl;
		
		quEff->InsertValues(wlen, queff/100.);
	}
	
	datafile.close(); //Cerrar el archivo
}

MySensitiveDetector::~MySensitiveDetector()
{}

//Permite recuperar información de las partículas
G4bool MySensitiveDetector::ProcessHits(G4Step *aStep, G4TouchableHistory *ROhist)
{
	G4Track *track = aStep->GetTrack(); //Recupera el camino 
	
	track->SetTrackStatus(fStopAndKill); //Mata a los fotones apenas entran al detector
	
	G4StepPoint *preStepPoint = aStep->GetPreStepPoint(); //Recupera donde entra
	G4StepPoint *postStepPoint = aStep->GetPostStepPoint(); //Recupera donde sale
	
	
//-----------------Recupera la posición donde entra al detector
//No usaremos esto porque no tenemos esta info en el experimento

	G4ThreeVector posPhoton = preStepPoint->GetPosition(); 
	G4ThreeVector momPhoton = preStepPoint->GetMomentum();
	G4double energy = preStepPoint->GetKineticEnergy(); 
	
	//Calculamos dos maneras distintas para comprobar
	G4double wlen =  (1.239841939*eV/momPhoton.mag())*1E+03;
	G4double wlen2 = (h_Planck * c_light) / energy;
	
	//G4cout << "Photon position" << posPhoton << G4endl; //Imprimir en consola
	
//-----------------Recupera la ID del detector en que se encontró cada fotón
//No usaremos esto porque queremos la posición, no ID

	const G4VTouchable *touchable = aStep->GetPreStepPoint()->GetTouchable(); // Obtiene ID
	//G4int copyNo = touchable->GetCopyNumber();
	//G4cout << "Copy number: "<< copyNo << G4endl; //Imprimir en consola
	
//-----------------Recupera la posición del detector en que se encontró cada fotón

	G4VPhysicalVolume *physVol = touchable->GetVolume(); //Obtiene el volumen del detector físico
	G4ThreeVector posDetector = physVol->GetTranslation(); //Obtiene la ID
	
	#ifndef G4MULTITHREADED
		//G4cout << "Detector position: " << posDetector << G4endl;
		//G4cout << "Photon wavelenght: " << wlen << G4endl;
	#endif
	
	G4int evt = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();
	
	G4AnalysisManager *man = G4AnalysisManager::Instance();
	
	man->FillNtupleIColumn(0,0,evt);
	man->FillNtupleDColumn(0,1,posPhoton[0]);
	man->FillNtupleDColumn(0,2,posPhoton[1]);
	man->FillNtupleDColumn(0,3,posPhoton[2]);
	man->FillNtupleDColumn(0,4,wlen2/nm);
	man->AddNtupleRow(0);
	
	//El if rechaza fotones por debajo de la eficiencia cuantica
	if(G4UniformRand() < quEff->Value(wlen))
	{
	man->FillNtupleIColumn(1,0,evt);
	man->FillNtupleDColumn(1,1,posDetector[0]);
	man->FillNtupleDColumn(1,2,posDetector[1]);
	man->FillNtupleDColumn(1,3,posDetector[2]);
	man->FillNtupleDColumn(1,4,wlen);
	man->AddNtupleRow(1);
	}
	return true;
}
