#include "stepping.hh"

MySteppingAction::MySteppingAction(MyEventAction *eventAction)
{
	fEventAction = eventAction;
}

MySteppingAction::~MySteppingAction()
{}

void MySteppingAction::UserSteppingAction(const G4Step *step)
{	
	//Verifica donde está la partícula en el paso actual
	G4LogicalVolume *volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
	
	//Verifica cual es el volumen del detectir sensible
	const MyDetectorConstruction * detectorConstruction = static_cast<const MyDetectorConstruction*> (G4RunManager::GetRunManager()->GetUserDetectorConstruction());
	G4LogicalVolume *fScoringVolume = detectorConstruction->GetScoringVolume();
	
	//Verifica que el volumen en el que está la partícula sea el detector sensible
	if(volume != fScoringVolume)
		return;
		
	//Guarda la deposición de energía en el paso dado	
	G4double edep = step->GetTotalEnergyDeposit();
	fEventAction->AddEdep(edep);
}
