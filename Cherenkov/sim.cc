/*///////////////////////////////////////////////////////////////////////////////////////////
Ahora crearemos nuestra simulacion, en esta version inicial solo crearemos la interfraz gráfica, GUI
*/////////////////////////////////////////////////////////////////////////////////////////////

//////////////INCLUIMOS LOS PAQUETES NECESARIOS///////////////////////////////////////////////

#include <iostream> //Incluir por C++
#include "G4RunManager.hh" //Maneja la física, los loops y coordina los otros componentes
#include "G4UImanager.hh" //Procesa los comandos de la terminal
#include "G4VisManager.hh" //Maneja el renderizado 3D
#include "G4VisExecutive.hh" //Maneja el renderizado 3D
#include "G4UIExecutive.hh" //Permite interactuar con la simulación

#include "construction.hh" //el archivo donde se define el detector
#include "physics.hh" 
#include "action.hh"

#include "G4MTRunManager.hh"
//////////////INICIAR RUTINA PRINCIPAL///////////////////////////////////////////////

int main(int argc, char** argv)
{
	//Creamos la interfaz de usuario
	G4UIExecutive *ui = 0;
	
	#ifdef G4MULTITHREADED
		//Creamos el multithread
		G4MTRunManager *runManager = new G4MTRunManager();	
	
	#else
		//Creamos el single thread
		G4RunManager *runManager = new G4RunManager(); //la llamamos runManager
	
	#endif
	
	runManager->SetUserInitialization(new MyDetectorConstruction()); //creamos el detector
	runManager->SetUserInitialization(new MyPhysicsList()); //Añadimos la física
	runManager->SetUserInitialization(new MyActionInitialization()); // Añadimos las partículas
		
	//la llamamos ui solo si hay argumentos
	if(argc ==1)
	{
		ui = new G4UIExecutive(argc, argv);
	} 
	
	//Creamos la variable que permite correr la ui
	G4VisManager *visManager = new G4VisExecutive(); //la llamamos visManager
	
	//Iniciamos el sistema de visualización
	visManager->Initialize();
	
	//Obtenemos el puntero del UImanager para procesar comandos
	G4UImanager *UImanager = G4UImanager::GetUIpointer();
	
	if(ui)
	{
	//Cargamos la macro con los comandos
	UImanager->ApplyCommand("/control/execute vis.mac");
	
	//Empezamos la sesión
	ui->SessionStart();
	
	// Then the UI
    	delete ui;
	}
	else
	{
		G4String command = "/control/execute " ;
		G4String fileName = argv[1];
		UImanager->ApplyCommand(command+fileName);
	}
	
	// We must delete the Visualization Manager first
    	delete visManager;

   	// Finally, the Run Manager (which deletes physics/detector)
    	delete runManager;
	return 0;
}
