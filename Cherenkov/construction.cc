#include "construction.hh" //Lee el archivo donde declaramos las funciones

/////////////////////////////////////////////////////////////////////////
///////////////////DEFINIENDO EL DETECTOR EN LA GUI////////////////////////////////
/////////////////////////////////////////////////////////////////////////

MyDetectorConstruction::MyDetectorConstruction() //Abre el constructor
{
	//Crea una opción en la GUI para modificar la GEOMETRIA del detector
	fMessenger = new G4GenericMessenger(this, "/detector/", "Detector Construction");
	
	//Filas y Columnas del arreglo de detectores
	nCols = 100;
	nRows = 100;
		
	//Especificando que podemos cambiar
	fMessenger->DeclareProperty("nCols", nCols, "Number of Columns in the detector");
	fMessenger->DeclareProperty("nRows", nRows, "Number of Rows in the detector");
	fMessenger->DeclareProperty("isCherenkov", isCherenkov, "Toggle Cherenkov setup");
	fMessenger->DeclareProperty("isCherenkovWater", isCherenkovWater, "Toggle CherenkovWater setup");
	fMessenger->DeclareProperty("isScintillator", isScintillator, "Toggle Scintillator setup");
	
	DefineMaterials();
	
	//Dimensiones del mundo a simular SON LOS MEDIOS ANCHOS   
	xWorld = 0.5*m;
	yWorld = 0.5*m;
	zWorld = 0.5*m;
	
	//Definimos el detector a abrir por defecto
	isCherenkov = false;
	isCherenkovWater = true;
	isScintillator = false;
}
 
MyDetectorConstruction::~MyDetectorConstruction() //Cierra el constructor
{}

/////////////////////////////////////////////////////////////////////////
///////////////////DEFINIENDO LOS MATERIALES EN LA SIMULACIÓN////////////
/////////////////////////////////////////////////////////////////////////

void MyDetectorConstruction::DefineMaterials()
{
	G4NistManager *nist = G4NistManager::Instance(); //Clase con materiales de GEANT4
	worldMat = nist->FindOrBuildMaterial("G4_AIR"); //Elegimos el material del mundo
	
//------------------------Cherenkov Aerogel

	SiO2 = new G4Material("SiO2",2.201*g/cm3,2); //Creamos el material
	SiO2->AddElement(nist->FindOrBuildElement("Si"),1); //Añadimos los elementos
	SiO2->AddElement(nist->FindOrBuildElement("O"),2); // Añadimos los elementos
	
	H2O = new G4Material("H2O",1.000*g/cm3,2); //Creamos el material
	H2O->AddElement(nist->FindOrBuildElement("H"),2); //Añadimos los elementos
	H2O->AddElement(nist->FindOrBuildElement("O"),1); // Añadimos los elementos
	
	C = nist->FindOrBuildElement("C"); //Añadimos un solo elemento
	
	//Ahora fabricamos el material mezclando sus componentes
	Aerogel = new G4Material("Aerogel", 0.200*g/cm3,3); //Definimos material y su densidad
	Aerogel->AddMaterial(SiO2,62.5*perCent); //Definimos la Mezcla
	Aerogel->AddMaterial(H2O,37.4*perCent); //Definimos la Mezcla
	Aerogel->AddElement(C,0.1*perCent); //Definimos la Mezcla
	
//------------------------Cherenkov Agua
	water = nist->FindOrBuildMaterial("G4_WATER"); //Elegimos el material
	
//------------------------ Scintillator
	
	Na = nist->FindOrBuildElement("Na"); //Añadimos un solo elemento
	I = nist->FindOrBuildElement("I"); //Añadimos un solo elemento
	
	NaI = new G4Material("NaI",3.67*g/cm3,2); //Creamos el material
	NaI->AddElement(Na,1); //Añadimos los elementos
	NaI->AddElement(I,1); //Añadimos los elementos
	
/////////////////////////////////////////////////////////////////////////
///////////////////DEFINIENDO LAS PROPIEDADES DE LOS MATERIALES//////////
/////////////////////////////////////////////////////////////////////////

//-----------------------Indices de Refracción

	G4double energy[2] = {1.23941939*eV/0.9,1.23941939*eV/0.2}; //Definimos 2 energías para la dispersión
	
	G4double rindexAerogel[2] = {1.1,1.1}; // Aerogel
	G4double rindexWater[2] = {1.333,1.333}; //Agua
	G4double rindexWorld[2] = {1.0,1.0}; //Aire
	G4double rindexNaI[2] = {1.78,1.78}; //Ioduro de Sodio
	
//-----------------------Indices de Reflexión
	G4double reflectivity[2] = {1.0,1.0}; //Para los detectores Centelladores
	
//-----------------------Asignación de las propiedades

	//Tablas de propiedades
	//Agua
	G4MaterialPropertiesTable * mptWater = new G4MaterialPropertiesTable();
	mptWater->AddProperty("RINDEX",energy, rindexWater, 2);
	
	//Aerogel
	G4MaterialPropertiesTable * mptAerogel = new G4MaterialPropertiesTable();
	mptAerogel->AddProperty("RINDEX",energy, rindexAerogel, 2);
	
	//Aire
	G4MaterialPropertiesTable * mptWorld = new G4MaterialPropertiesTable();
	mptWorld->AddProperty("RINDEX",energy, rindexWorld, 2);
	
	//Le asignamos la tabla al material
	Aerogel->SetMaterialPropertiesTable(mptAerogel);
	water->SetMaterialPropertiesTable(mptWater);
	worldMat->SetMaterialPropertiesTable(mptWorld);
	
	
//--------------------Configuración de los Centelladores
	G4double fraction[2]= {1.0,1.0};
	
	//Tabla de Propiedades
	G4MaterialPropertiesTable *mptNaI = new G4MaterialPropertiesTable();
	mptNaI->AddProperty("RINDEX",energy,rindexNaI,2); //Indice de Refracción
	mptNaI->AddProperty("SCINTILLATIONCOMPONENT1",energy,fraction,2); //Modelamos el espectro de fotones
	mptNaI->AddConstProperty("SCINTILLATIONYIELD",38./keV); //Cuantos fotones x perdida de energía se crean
	mptNaI->AddConstProperty("SCINTILLATIONTIMECONSTANT1",250*ns); //Decay time para el scintillator
	mptNaI->AddConstProperty("SCINTILLATIONYIELD1",1.); //Crea el ancho de la distribución de fotones
	mptNaI->AddConstProperty("RESOLUTIONSCALE",1.0); // ??
	
	NaI->SetMaterialPropertiesTable(mptNaI);

//----------------------Recubierto Reflectante para centelladores
	mirrorSurface = new G4OpticalSurface("mirrorSurface");
	
	mirrorSurface->SetType(dielectric_metal);
	mirrorSurface->SetFinish(ground);
	mirrorSurface->SetModel(unified);
	
	G4MaterialPropertiesTable *mptMirror = new G4MaterialPropertiesTable();
	mptMirror->AddProperty("REFLECTIVITY",energy,reflectivity,2);
	mirrorSurface->SetMaterialPropertiesTable(mptMirror);
}	

/////////////////////////////////////////////////////////////////////////
///////////////////DETECTOR DE CHERENKOV EN AGUA/////////////////////////
/////////////////////////////////////////////////////////////////////////

void MyDetectorConstruction::ConstructCherenkovWater()
{
	//Definimos espacio entre el fin de la simulación y el tanque de agua
	xMargen = 0.05*m; xLim = xWorld - xMargen;
	yMargen = 0.05*m; yLim = yWorld - yMargen;
	zMargen = 0.01*m; zLim = zWorld - zMargen;
	
	//------------------------Creamos un volumen cúbico para el radiador
	solidRadiator = new G4Box("solidRadiator",xLim,yLim,zLim);
	
	logicRadiator = new G4LogicalVolume(solidRadiator, water,"logicalRadiator");
	
	fScoringVolume = logicRadiator;
	
	physRadiator = new G4PVPlacement(0,G4ThreeVector(0.,0.,0.),logicRadiator,"physRadiator",logicWorld,false,0,true); 
	
        //-----------------------Creamos un arreglo de detectores
	G4double detHalfX = xLim / nRows;
	G4double detHalfY = yLim / nCols;
	G4double detHalfZ = 0.01*m; // Mitad del grosor del detector (1 cm)


	solidDetector = new G4Box("solidDetector",detHalfX,detHalfY,detHalfZ);
	logicDetector = new G4LogicalVolume(solidDetector, worldMat,"logicalDetector");
	
	//Usamos un ciclo for para crear cada uno de los detectores individuales
	for(G4int i = 0; i < nRows; i++){
		for(G4int j = 0; j < nCols; j++){
		
			G4double xPos = -xLim +(2*i+1)*detHalfX;
			G4double yPos = -yLim +(2*j+1)*detHalfY;
			G4double zPos = zLim - detHalfZ;
				
			physDetector = new G4PVPlacement(0,G4ThreeVector(xPos,yPos,zPos),logicDetector,"physDetector",logicRadiator,false,j+i*nCols,true);	
		}
	}

}

/////////////////////////////////////////////////////////////////////////
///////////////////DETECTOR DE CHERENKOV EN AEROGEL//////////////////////
/////////////////////////////////////////////////////////////////////////
void MyDetectorConstruction::ConstructCherenkov()
{
	//------------------------Creamos un volumen cúbico de 1 m3 (x,y,z) para el radiador
	solidRadiator = new G4Box("solidRadiator",0.4*m,0.4*m,0.01*m);
	
	logicRadiator = new G4LogicalVolume(solidRadiator, Aerogel,"logicalRadiator");
	
	fScoringVolume = logicRadiator;
	
	physRadiator = new G4PVPlacement(0,G4ThreeVector(0.,0.,0.25*m),logicRadiator,"physRadiator",logicWorld,false,0,true); 
	
//------------------------Creamos un arreglo de detectores
	solidDetector = new G4Box("solidDetector",xWorld/nRows,yWorld/nCols,0.01*m);
	
	logicDetector = new G4LogicalVolume(solidDetector, worldMat,"logicalDetector");
	//Usamos un ciclo for para crear cada uno de los detectores individuales
	for(G4int i = 0; i < nRows; i++){
		for(G4int j = 0; j < nCols; j++){
			physDetector = new G4PVPlacement(0,G4ThreeVector(-0.5*m + (i+0.5)*m/nRows,-0.5*m + (j+0.5)*m/nCols,0.49*m),logicDetector,"physDetector",logicWorld,false,j+i*nCols,true);	
		}
	}
	
// G4PVPlacement(inclinación,centro,volumen_anterior,nombre,volumen_madre,false,0,true)
}

/////////////////////////////////////////////////////////////////////////
///////////////////DETECTOR CENTELLADOR//////////////////////////////////
/////////////////////////////////////////////////////////////////////////

void MyDetectorConstruction::ConstructScintillator()
{
	solidScintillator = new G4Box("solidScintillator", 5*cm, 5*cm, 6*cm);
	
	logicScintillator = new G4LogicalVolume(solidScintillator, NaI,"LogicalScintillator");
	
	G4LogicalSkinSurface *skin = new G4LogicalSkinSurface("skin",logicWorld,mirrorSurface);
	
	solidDetector = new G4Box("solidDetector",1*cm,5*cm,6*cm);
	
	logicDetector = new G4LogicalVolume(solidDetector,worldMat,"logicDetector");
	
	fScoringVolume = logicScintillator;
	
	for(G4int i=0;i<6;i++)
	{	
		for(G4int j=0; j<16; j++)
		{
			G4Rotate3D rotZ(j*22.5*deg, G4ThreeVector(0,0,1));
			G4Translate3D transXScint(G4ThreeVector(5./tan(22.5/2*deg)*cm + 5.*cm,0*cm,-40*cm + i*15*cm));
			
			G4Translate3D transXDet(G4ThreeVector(5./tan(22.5/2*deg)*cm + 6.*cm+ 5.*cm,0*cm,-40*cm + i*15*cm));
			G4Transform3D transformDet = (rotZ)*(transXDet);
			G4Transform3D transformScint = (rotZ)*(transXScint);
			
			physScintillator = new G4PVPlacement(transformScint,logicScintillator,"physScintillator",logicWorld,false,0,true);
			physDetector = new G4PVPlacement(transformDet,logicDetector,"physDetector",logicWorld,false,0,true);	
		}
	}
}

/////////////////////////////////////////////////////////////////////////
///////////////////CONTRUIR EL MUNDO + DETECTOR SELECIONADO//////////////
/////////////////////////////////////////////////////////////////////////
G4VPhysicalVolume *MyDetectorConstruction::Construct()
{
	
	
	// 1. Properly notify the geometry manager
	G4GeometryManager::GetInstance()->OpenGeometry();
	
	// 1. Clean up old geometry if it exists (Optional but good practice)
    	G4PhysicalVolumeStore::GetInstance()->Clean();
    	G4LogicalVolumeStore::GetInstance()->Clean();
    	G4SolidStore::GetInstance()->Clean();

//------------------------Creamos un volumen cúbico de 0.125 m3 (x,y,z) relleno de aire
	solidWorld = new G4Box("solidWorld", xWorld,yWorld,zWorld); //Definimos el volumen
	
	logicWorld = new G4LogicalVolume(solidWorld,worldMat,"logicWorld"); //Lo rellenamos
	
	physWorld = new G4PVPlacement(0,G4ThreeVector(0.,0.,0.),logicWorld,"physWorld",0,false,0,true); //Lo colocamos en el mundo
	
	if(isCherenkov)
		ConstructCherenkov();
	
	if(isCherenkovWater)
		ConstructCherenkovWater();
		
	if(isScintillator)
		ConstructScintillator();
		
	return physWorld;		
}

void MyDetectorConstruction::ConstructSDandField()
{
	//Creando la parte sensible del detector
	MySensitiveDetector * sensDet = new MySensitiveDetector("SensitiveDetector"); 

	//Asignando el detector sensible al detector físico
	if(logicDetector != NULL) 
		logicDetector->SetSensitiveDetector(sensDet);
		
}

