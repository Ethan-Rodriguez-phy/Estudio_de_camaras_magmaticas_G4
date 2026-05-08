#include "run.hh"

MyRunAction::MyRunAction()
{
//-----------Creamos el manager
	G4AnalysisManager *man = G4AnalysisManager::Instance();
//-----------Indicamos que guardaremos en el archivo ROOT

//-----------Tupla para todos los fotones

	man->CreateNtuple("Photons","Photons"); //Nombre de las columnas
	man->CreateNtupleIColumn("fEvent"); //Numero de evento
	man->CreateNtupleDColumn("fX"); //Posición X
	man->CreateNtupleDColumn("fY"); //Posición Y
	man->CreateNtupleDColumn("fZ"); //Posición Z
	man->CreateNtupleDColumn("fWlen"); //Longitud de onda
	man->FinishNtuple(0); //Fin de tupla 1, por eso el 0

//-----------Tupla para los fotones detectados, acontando por efficiencia del detector

	man->CreateNtuple("Hits","Hits"); //Nombre de las columnas
	man->CreateNtupleIColumn("fEvent"); //Numero de evento
	man->CreateNtupleDColumn("fX"); //Posición X
	man->CreateNtupleDColumn("fY"); //Posición Y
	man->CreateNtupleDColumn("fZ"); //Posición Z
	man->CreateNtupleDColumn("fWlen"); //Longitud de onda
	man->FinishNtuple(1);
		
//---------Tupla para guardar las deposiciones de energía

	man->CreateNtuple("Scoring", "Scoring");
	man->CreateNtupleDColumn("fEdep");
	man->FinishNtuple(2);
}

MyRunAction::~MyRunAction()
{}

//Indicaremos al programa donde y que guardar cada vez que se haga una simulación

//--------------Crear archivo ROOT segun ID
void MyRunAction::BeginOfRunAction(const G4Run* run)
{
	G4AnalysisManager *man = G4AnalysisManager::Instance();	
	
	G4int runID = run->GetRunID();
	std::stringstream strRunID;
	strRunID<<runID;
	
	man->OpenFile("output"+strRunID.str()+".root");
}

//--------------Guardar datos en el archivo ROOT
void MyRunAction::EndOfRunAction(const G4Run*)
{
	G4AnalysisManager *man = G4AnalysisManager::Instance();
	
	man->Write(); //Empezamos a escribir
	man->CloseFile(); //Lo cerramos
}


