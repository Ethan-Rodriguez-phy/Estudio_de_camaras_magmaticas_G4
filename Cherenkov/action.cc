#include "action.hh"

MyActionInitialization::MyActionInitialization()
{}

MyActionInitialization::~MyActionInitialization()
{}
//--------------------Rutina Principal

void MyActionInitialization::BuildForMaster() const
{
	MyRunAction *runAction = new MyRunAction();
	SetUserAction(runAction); //Maneja el multi thread
}

void MyActionInitialization::Build() const
{
	MyPrimaryGenerator *generator = new MyPrimaryGenerator();
	SetUserAction(generator); //Dispara la partícula
	
	MyRunAction *runAction = new MyRunAction();
	SetUserAction(runAction); //Indica como guardar la información
	
	MyEventAction *eventAction = new MyEventAction(runAction);
	SetUserAction(eventAction); //Asigna nuestra función para manejar cada evento
	
	MySteppingAction *steppingAction = new MySteppingAction(eventAction);
	SetUserAction(steppingAction); //Asigna nuestra función para manejar cada paso
}
