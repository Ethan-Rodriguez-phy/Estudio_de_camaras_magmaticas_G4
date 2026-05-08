//////////////////////////////Including libraries////////////////////////////////    
//////Read TFiles and TTrees, also basic functions////
#include "TFile.h"
#include "TTree.h"
#include "TMath.h"
#include <iostream>
#include "TString.h"
#include "TCut.h"
/////To create plots of histograms////
#include"TCanvas.h"
#include "TH1F.h"
#include "TLegend.h"  
#include "THStack.h"
#include "TPaveStats.h"

void plots(){

TFile *data = new TFile("/home/ethan/geant4/geant4-v11.4.0-install/share/Geant4/geant4make/Cherenkov/build/output0.root");

TTree *t_photons = (TTree*)data->Get("Photons");
TTree *t_hits = (TTree*)data->Get("Hits");
TTree *t_scoring = (TTree*)data->Get("Scoring");

//Photon histograms
t_photons->Draw("fEvent>>photon_h_temp0(10000)","", "goff");
t_photons->Draw("fX>>photon_h_temp1(10000)","", "goff");
t_photons->Draw("fY>>photon_h_temp2(10000)","", "goff");
t_photons->Draw("fZ>>photon_h_temp3(10000)","", "goff");
t_photons->Draw("fWlen>>photon_h_temp4(10000)","", "goff");

TH1F *photon_h_temp0 = (TH1F*)gDirectory->Get("photon_h_temp0");
TH1F *photon_h_temp1 = (TH1F*)gDirectory->Get("photon_h_temp1");
TH1F *photon_h_temp2 = (TH1F*)gDirectory->Get("photon_h_temp2");
TH1F *photon_h_temp3 = (TH1F*)gDirectory->Get("photon_h_temp3");
TH1F *photon_h_temp4 = (TH1F*)gDirectory->Get("photon_h_temp4");

// 2. Define the percentiles you want to keep (2.5% to 97.5% = middle 95%)
Double_t percentiles[2] = {0.025, 0.975};

Double_t photon_boundaries0[2];
Double_t photon_boundaries1[2]; 
Double_t photon_boundaries2[2]; 
Double_t photon_boundaries3[2]; 
Double_t photon_boundaries4[2];  
    
// Calculate the exact X coordinates for those percentiles
photon_h_temp0->GetQuantiles(2, photon_boundaries0, percentiles);
photon_h_temp1->GetQuantiles(2, photon_boundaries1, percentiles);
photon_h_temp2->GetQuantiles(2, photon_boundaries2, percentiles);
photon_h_temp3->GetQuantiles(2, photon_boundaries3, percentiles);
photon_h_temp4->GetQuantiles(2, photon_boundaries4, percentiles);

//Bin width 1cm

Int_t photon_nbin0 = (Int_t)(photon_boundaries0[1] - photon_boundaries0[0]);
Int_t photon_nbin1 = (Int_t)(photon_boundaries1[1] - photon_boundaries1[0]);
Int_t photon_nbin2 = (Int_t)(photon_boundaries2[1] - photon_boundaries2[0]);
Int_t photon_nbin3 = (Int_t)(photon_boundaries3[1] - photon_boundaries3[0]);
Int_t photon_nbin4 = (Int_t)(photon_boundaries4[1] - photon_boundaries4[0]);

//real histograms
TH1F *photon_h_pho_evt = new TH1F("photon_h_pho_evt", "Photons emited", photon_nbin0, photon_boundaries0[0], photon_boundaries0[1]);
TH1F *photon_h_pho_x = new TH1F("photon_h_pho_x", "Photon x positions", photon_nbin1, photon_boundaries1[0], photon_boundaries1[1]);
TH1F *photon_h_pho_y = new TH1F("photon_h_pho_y", "Photon y positions", photon_nbin2, photon_boundaries2[0], photon_boundaries2[1]);
TH1F *photon_h_pho_z = new TH1F("photon_h_pho_z", "Photon z positions", photon_nbin3+40, photon_boundaries3[0]-20, photon_boundaries3[1]+20);
TH1F *photon_h_pho_wlen = new TH1F("photon_h_pho_wlen", "Photon Wavelenghts", photon_nbin4, photon_boundaries4[0], photon_boundaries4[1]);


t_photons->Draw("fEvent>>photon_h_pho_evt", "", "goff");
t_photons->Draw("fX>>photon_h_pho_x", "", "goff");
t_photons->Draw("fY>>photon_h_pho_y", "", "goff");
t_photons->Draw("fZ>>photon_h_pho_z", "", "goff");
t_photons->Draw("fWlen>>photon_h_pho_wlen", "", "goff");

// Clean up temps
delete photon_h_temp0; delete photon_h_temp1; delete photon_h_temp2; delete photon_h_temp3; delete photon_h_temp4;

    // 7. Setup Canvas grid
    TCanvas *c0 = new TCanvas("c0","Photon Data Grid", 1200, 800);
    c0->Divide(3, 2); // Splits the canvas into 3 columns and 2 rows (6 spots total)

    // 8. Draw to individual pads
    c0->cd(1); // Move to spot 1
    photon_h_pho_evt->SetLineWidth(3);
    photon_h_pho_evt->SetMaximum(photon_h_pho_evt->GetMaximum() * 1.2);
    photon_h_pho_evt->GetXaxis()->SetTitle("Event ID");
    photon_h_pho_evt->GetYaxis()->SetTitle("Number of Photons(bin_width 1 event)");
    photon_h_pho_evt->Draw("HIST");

    c0->cd(2); // Move to spot 2
    photon_h_pho_x->SetLineWidth(3);
    photon_h_pho_x->SetMaximum(photon_h_pho_x->GetMaximum() * 1.2);
    photon_h_pho_x->GetXaxis()->SetTitle("x distance [mm]");
    photon_h_pho_x->GetYaxis()->SetTitle("Number of Photons(bin_width 1 mm)");
    photon_h_pho_x->Draw("HIST");

    c0->cd(3); // Move to spot 3
    photon_h_pho_y->SetLineWidth(3);
    photon_h_pho_y->SetMaximum(photon_h_pho_y->GetMaximum() * 1.2);
    photon_h_pho_y->GetXaxis()->SetTitle("y distance [mm]");
    photon_h_pho_y->GetYaxis()->SetTitle("Number of Photons(bin_width 1 mm)");
    photon_h_pho_y->Draw("HIST");

    c0->cd(4); // Move to spot 4
    photon_h_pho_z->SetLineWidth(3);
    photon_h_pho_z->SetMaximum(photon_h_pho_z->GetMaximum() * 1.2);
    photon_h_pho_z->GetXaxis()->SetTitle("z distance [mm]");
    photon_h_pho_z->GetYaxis()->SetTitle("Number of Photons(bin_width 1 mm)");
    photon_h_pho_z->Draw("HIST");

    c0->cd(5); // Move to spot 5
    photon_h_pho_wlen->SetLineWidth(3);
    photon_h_pho_wlen->SetMaximum(photon_h_pho_wlen->GetMaximum() * 1.2);
    photon_h_pho_wlen->GetXaxis()->SetTitle("Wavelenght [nm]");
    photon_h_pho_wlen->GetYaxis()->SetTitle("Number of Photons(bin_width 1 nm)");
    photon_h_pho_wlen->Draw("HIST");

    // Save
    c0->SaveAs("/home/ethan/geant4/geant4-v11.4.0-install/share/Geant4/geant4make/Cherenkov/build/plots/photons_all_distributions.pdf");
    
    
//Detected Photons    

t_hits->Draw("fEvent>>det_h_temp0(10000)","", "goff");
t_hits->Draw("fX>>det_h_temp1(10000)","", "goff");
t_hits->Draw("fY>>det_h_temp2(10000)","", "goff");
t_hits->Draw("fZ>>det_h_temp3(10000)","", "goff");
t_hits->Draw("fWlen>>det_h_temp4(10000)","", "goff");    
        
TH1F *det_h_temp0 = (TH1F*)gDirectory->Get("det_h_temp0");
TH1F *det_h_temp1 = (TH1F*)gDirectory->Get("det_h_temp1");
TH1F *det_h_temp2 = (TH1F*)gDirectory->Get("det_h_temp2");
TH1F *det_h_temp3 = (TH1F*)gDirectory->Get("det_h_temp3");
TH1F *det_h_temp4 = (TH1F*)gDirectory->Get("det_h_temp4");

Double_t det_boundaries0[2];
Double_t det_boundaries1[2]; 
Double_t det_boundaries2[2]; 
Double_t det_boundaries3[2]; 
Double_t det_boundaries4[2];  
    
// Calculate the exact X coordinates for those percentiles
det_h_temp0->GetQuantiles(2, det_boundaries0, percentiles);
det_h_temp1->GetQuantiles(2, det_boundaries1, percentiles);
det_h_temp2->GetQuantiles(2, det_boundaries2, percentiles);
det_h_temp3->GetQuantiles(2, det_boundaries3, percentiles);
det_h_temp4->GetQuantiles(2, det_boundaries4, percentiles);

//Bin width 1cm

Int_t det_nbin0 = (Int_t)(det_boundaries0[1] - det_boundaries0[0]);
Int_t det_nbin1 = (Int_t)(det_boundaries1[1] - det_boundaries1[0]);
Int_t det_nbin2 = (Int_t)(det_boundaries2[1] - det_boundaries2[0]);
Int_t det_nbin3 = (Int_t)(det_boundaries3[1] - det_boundaries3[0]);
Int_t det_nbin4 = (Int_t)(det_boundaries4[1] - det_boundaries4[0]);

//real histograms
TH1F *det_h_pho_evt = new TH1F("det_h_pho_evt", "Photons detected", det_nbin0, det_boundaries0[0], det_boundaries0[1]);
TH1F *det_h_pho_x = new TH1F("det_h_pho_x", "Photon x positions", det_nbin1, det_boundaries1[0], det_boundaries1[1]);
TH1F *det_h_pho_y = new TH1F("det_h_pho_y", "Photon y positions", det_nbin2, det_boundaries2[0], det_boundaries2[1]);
TH1F *det_h_pho_z = new TH1F("det_h_pho_z", "Photon z positions", det_nbin3+40, det_boundaries3[0]-20, det_boundaries3[1]+20);
TH1F *det_h_pho_wlen = new TH1F("det_h_pho_wlen", "Photon Wavelenghts", det_nbin4, det_boundaries4[0], det_boundaries4[1]);

t_hits->Draw("fEvent>>det_h_pho_evt", "", "goff");
t_hits->Draw("fX>>det_h_pho_x", "", "goff");
t_hits->Draw("fY>>det_h_pho_y", "", "goff");
t_hits->Draw("fZ>>det_h_pho_z", "", "goff");
t_hits->Draw("fWlen>>det_h_pho_wlen", "", "goff");

// Clean up temps
delete det_h_temp0; delete det_h_temp1; delete det_h_temp2; delete det_h_temp3; delete det_h_temp4;

    // 7. Setup Canvas grid
    TCanvas *c1 = new TCanvas("c1","det Data Grid", 1200, 800);
    c1->Divide(3, 2); // Splits the canvas into 3 columns and 2 rows (6 spots total)

    // 8. Draw to individual pads
    c1->cd(1); // Move to spot 1
    det_h_pho_evt->SetLineWidth(3);
    det_h_pho_evt->SetMaximum(det_h_pho_evt->GetMaximum() * 1.2);
    det_h_pho_evt->GetXaxis()->SetTitle("Event ID");
    det_h_pho_evt->GetYaxis()->SetTitle("Number of Photons(bin_width 1 event)");
    det_h_pho_evt->Draw("HIST");

    c1->cd(2); // Move to spot 2
    det_h_pho_x->SetLineWidth(3);
    det_h_pho_x->SetMaximum(det_h_pho_x->GetMaximum() * 1.2);
    det_h_pho_x->GetXaxis()->SetTitle("x distance [mm]");
    det_h_pho_x->GetYaxis()->SetTitle("Number of Photons(bin_width 1 mm)");
    det_h_pho_x->Draw("HIST");

    c1->cd(3); // Move to spot 3
    det_h_pho_y->SetLineWidth(3);
    det_h_pho_y->SetMaximum(det_h_pho_y->GetMaximum() * 1.2);
    det_h_pho_y->GetXaxis()->SetTitle("y distance [mm]");
    det_h_pho_y->GetYaxis()->SetTitle("Number of Photons(bin_width 1 mm)");
    det_h_pho_y->Draw("HIST");

    c1->cd(4); // Move to spot 4
    det_h_pho_z->SetLineWidth(3);
    det_h_pho_z->SetMaximum(det_h_pho_z->GetMaximum() * 1.2);
    det_h_pho_z->GetXaxis()->SetTitle("z distance [mm]");
    det_h_pho_z->GetYaxis()->SetTitle("Number of Photons(bin_width 1 mm)");
    det_h_pho_z->Draw("HIST");

    c1->cd(5); // Move to spot 5
    det_h_pho_wlen->SetLineWidth(3);
    det_h_pho_wlen->SetMaximum(det_h_pho_wlen->GetMaximum() * 1.2);
    det_h_pho_wlen->GetXaxis()->SetTitle("Wavelenght [nm]");
    det_h_pho_wlen->GetYaxis()->SetTitle("Number of Photons(bin_width 1 nm)");
    det_h_pho_wlen->Draw("HIST");

    // Save
    c1->SaveAs("/home/ethan/geant4/geant4-v11.4.0-install/share/Geant4/geant4make/Cherenkov/build/plots/det_all_distributions.pdf");    

//Energy deposition
//filtering outlayers    
t_scoring->Draw("fEdep>>sc_h_temp(10000)","","goff");

TH1F *sc_h_temp = (TH1F*)gDirectory->Get("sc_h_temp");

Double_t sc_boundaries[2];  
sc_h_temp->GetQuantiles(2, sc_boundaries, percentiles);

//Bin resolution
Int_t sc_nbin = (Int_t)(sc_boundaries[1]);

//True hist
TH1F *sc_h_pho_Edep = new TH1F("sc_h_pho_Edep", "Total energy deposited", (sc_nbin+2)/0.05,0, sc_boundaries[1]+2);
t_scoring->Draw("fEdep>>sc_h_pho_Edep", "", "goff");

//Deleting temportal
delete sc_h_temp;

//Plotting
TCanvas *c2 = new TCanvas("c2", "Scoring Data",1200,800);
sc_h_pho_Edep->SetLineWidth(3);
sc_h_pho_Edep->SetMaximum(sc_h_pho_Edep->GetMaximum() * 1.2);
sc_h_pho_Edep->GetXaxis()->SetTitle("Energy [MeV]");
sc_h_pho_Edep->GetYaxis()->SetTitle("Total energy deposited GeV(bin_width 0.05 MeV)");
sc_h_pho_Edep->Draw("HIST");
        // Save
    c2->SaveAs("/home/ethan/geant4/geant4-v11.4.0-install/share/Geant4/geant4make/Cherenkov/build/plots/sc_Edep.pdf");   
}
