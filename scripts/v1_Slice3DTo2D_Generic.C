// ======================================================
// v1_Slice_Generic_WithTrajectories.C
// 2D slices + per-slice optimization trajectories
// ======================================================

#include <TFile.h>
#include <TH3D.h>
#include <TH2D.h>
#include <TGraph.h>
#include <TCanvas.h>
#include <TStyle.h>
#include <TSystem.h>
#include <iostream>
#include <string>

enum class SliceMode {
  XY_at_Z = 0,
  XZ_at_Y = 1,
  YZ_at_X = 2
};

void v1_Slice3DTo2D_Generic(
    const char* inputFile,
    const char* histName,
    int sliceModeInt,
    const char* xlabel,
    const char* ylabel,
    const char* zlabel,
    const char* outDir = "Results"
)
{
  gSystem->mkdir(outDir, kTRUE);
  gStyle->SetOptStat(0);
  gStyle->SetPalette(kBird);

  SliceMode sliceMode = static_cast<SliceMode>(sliceModeInt);

  TFile* f = TFile::Open(inputFile, "READ");
  if (!f || f->IsZombie()) return;

  TH3D* h3 = dynamic_cast<TH3D*>(f->Get(histName));
  if (!h3) return;

  int nx = h3->GetNbinsX();
  int ny = h3->GetNbinsY();
  int nz = h3->GetNbinsZ();

  int nSlices =
    (sliceMode == SliceMode::XY_at_Z ? nz :
     sliceMode == SliceMode::XZ_at_Y ? ny : nx);

  // =====================================================
  // Loop over slices
  // =====================================================
  for (int k = 1; k <= nSlices; ++k) {

    TH2D* h2 = nullptr;
    TGraph* gtraj = new TGraph();
    int ip = 0;

    std::string sliceLabel;

    // ==============================================
    // X vs Y @ fixed Z
    // ==============================================
    if (sliceMode == SliceMode::XY_at_Z) {

      sliceLabel = h3->GetZaxis()->GetBinLabel(k);

      h2 = new TH2D(Form("h2_xy_z%d",k),
        Form("%s vs %s @ %s=%s",
             xlabel, ylabel, zlabel, sliceLabel.c_str()),
        nx,0.5,nx+0.5, ny,0.5,ny+0.5);

      for (int i=1;i<=nx;++i){
        for (int j=1;j<=ny;++j){
          double v = h3->GetBinContent(i,j,k);
          h2->SetBinContent(i,j,v);
          gtraj->SetPoint(ip++, ip, v);
        }
      }
    }

    // ==============================================
    // X vs Z @ fixed Y
    // ==============================================
    else if (sliceMode == SliceMode::XZ_at_Y) {

      sliceLabel = h3->GetYaxis()->GetBinLabel(k);

      h2 = new TH2D(Form("h2_xz_y%d",k),
        Form("%s vs %s @ %s=%s",
             xlabel, zlabel, ylabel, sliceLabel.c_str()),
        nx,0.5,nx+0.5, nz,0.5,nz+0.5);

      for (int i=1;i<=nx;++i){
        for (int j=1;j<=nz;++j){
          double v = h3->GetBinContent(i,k,j);
          h2->SetBinContent(i,j,v);
	  gtraj->SetPoint(ip, ip, v);
	  ++ip;
        }
      }
    }

    // ==============================================
    // Y vs Z @ fixed X
    // ==============================================
    else {

      sliceLabel = h3->GetXaxis()->GetBinLabel(k);

      h2 = new TH2D(Form("h2_yz_x%d",k),
        Form("%s vs %s @ %s=%s",
             ylabel, zlabel, xlabel, sliceLabel.c_str()),
        ny,0.5,ny+0.5, nz,0.5,nz+0.5);

      for (int i=1;i<=ny;++i){
        for (int j=1;j<=nz;++j){
          double v = h3->GetBinContent(k,i,j);
          h2->SetBinContent(i,j,v);
          gtraj->SetPoint(ip, ip, v);
	  ++ip;

        }
      }
    }

    // ==============================================
    // Draw 2D slice
    // ==============================================
    TCanvas c1;
    h2->GetZaxis()->SetTitle("Significance");
    h2->Draw("COLZ TEXT45");
    c1.SaveAs(Form("%s/%s_slice_%d.png",outDir,histName,k));
    c1.SaveAs(Form("%s/%s_slice_%d.pdf",outDir,histName,k));

    // ==============================================
    // Draw trajectory
    // ==============================================
    TCanvas c2;
    gtraj->SetTitle(
      Form("Optimization trajectory @ %s=%s;Scan index;Significance",
           (sliceMode==SliceMode::XY_at_Z ? zlabel :
            sliceMode==SliceMode::XZ_at_Y ? ylabel : xlabel),
           sliceLabel.c_str())
    );
    gtraj->SetLineWidth(2);
    gtraj->Draw("AL");
    c2.SaveAs(Form("%s/%s_trajectory_slice_%d.png",outDir,histName,k));
    c2.SaveAs(Form("%s/%s_trajectory_slice_%d.pdf",outDir,histName,k));

    delete h2;
    delete gtraj;
  }

  f->Close();
}

// // ======================================================
// // v1_Slice_Generic.C
// // Generic slicer + optimization trajectory
// // ======================================================

// #include <TFile.h>
// #include <TH3D.h>
// #include <TH2D.h>
// #include <TGraph.h>
// #include <TCanvas.h>
// #include <TStyle.h>
// #include <TSystem.h>
// #include <iostream>
// #include <string>

// // ======================================================
// // Slice modes (ROOT-safe via int)
// // ======================================================

// enum class SliceMode {
//   XY_at_Z = 0,  // X vs Y for fixed Z
//   XZ_at_Y = 1,  // X vs Z for fixed Y
//   YZ_at_X = 2   // Y vs Z for fixed X
// };

// // ======================================================
// // MAIN
// // ======================================================

// void v1_Slice3DTo2D_Generic(
//     const char* inputFile,
//     const char* histName,
//     int sliceModeInt,          // 0,1,2
//     const char* xlabel,
//     const char* ylabel,
//     const char* zlabel,
//     const char* outDir = "Results"
// )
// {
//   gSystem->mkdir(outDir, kTRUE);
//   gStyle->SetOptStat(0);
//   gStyle->SetPalette(kBird);

//   SliceMode sliceMode = static_cast<SliceMode>(sliceModeInt);

//   // ----------------------------------
//   // Open file
//   // ----------------------------------
//   TFile* f = TFile::Open(inputFile, "READ");
//   if (!f || f->IsZombie()) {
//     std::cerr << "Cannot open file\n";
//     return;
//   }

//   TH3D* h3 = dynamic_cast<TH3D*>(f->Get(histName));
//   if (!h3) {
//     std::cerr << "Histogram not found or not TH3D\n";
//     return;
//   }

//   int nx = h3->GetNbinsX();
//   int ny = h3->GetNbinsY();
//   int nz = h3->GetNbinsZ();

//   // =====================================================
//   // SLICE
//   // =====================================================
//   for (int k = 1; k <= (sliceMode==SliceMode::XY_at_Z ? nz :
//                         sliceMode==SliceMode::XZ_at_Y ? ny : nx); ++k) {

//     TH2D* h2 = nullptr;
//     std::string title;

//     // ------------------------------
//     // X vs Y @ fixed Z
//     // ------------------------------
//     if (sliceMode == SliceMode::XY_at_Z) {

//       const char* fixed = h3->GetZaxis()->GetBinLabel(k);
//       title = Form("%s vs %s @ %s=%s",
//                    xlabel, ylabel, zlabel, fixed);

//       h2 = new TH2D(Form("h2_xy_z%d",k), title.c_str(),
//                     nx,0.5,nx+0.5,
//                     ny,0.5,ny+0.5);

//       for (int i=1;i<=nx;++i)
//         for (int j=1;j<=ny;++j)
//           h2->SetBinContent(i,j,h3->GetBinContent(i,j,k));
//     }

//     // ------------------------------
//     // X vs Z @ fixed Y
//     // ------------------------------
//     else if (sliceMode == SliceMode::XZ_at_Y) {

//       const char* fixed = h3->GetYaxis()->GetBinLabel(k);
//       title = Form("%s vs %s @ %s=%s",
//                    xlabel, zlabel, ylabel, fixed);

//       h2 = new TH2D(Form("h2_xz_y%d",k), title.c_str(),
//                     nx,0.5,nx+0.5,
//                     nz,0.5,nz+0.5);

//       for (int i=1;i<=nx;++i)
//         for (int j=1;j<=nz;++j)
//           h2->SetBinContent(i,j,h3->GetBinContent(i,k,j));
//     }

//     // ------------------------------
//     // Y vs Z @ fixed X
//     // ------------------------------
//     else {

//       const char* fixed = h3->GetXaxis()->GetBinLabel(k);
//       title = Form("%s vs %s @ %s=%s",
//                    ylabel, zlabel, xlabel, fixed);

//       h2 = new TH2D(Form("h2_yz_x%d",k), title.c_str(),
//                     ny,0.5,ny+0.5,
//                     nz,0.5,nz+0.5);

//       for (int i=1;i<=ny;++i)
//         for (int j=1;j<=nz;++j)
//           h2->SetBinContent(i,j,h3->GetBinContent(k,i,j));
//     }

//     h2->GetXaxis()->SetTitle(sliceMode==SliceMode::XY_at_Z ? xlabel :
//                              sliceMode==SliceMode::XZ_at_Y ? xlabel : ylabel);
//     h2->GetYaxis()->SetTitle(sliceMode==SliceMode::XY_at_Z ? ylabel : zlabel);
//     h2->GetZaxis()->SetTitle("Significance");

//     TCanvas c;
//     h2->Draw("COLZ TEXT45");
//     c.SaveAs(Form("%s/%s_slice_%d.png",outDir,histName,k));
//     c.SaveAs(Form("%s/%s_slice_%d.pdf",outDir,histName,k));

//     delete h2;
//   }

//   // =====================================================
//   // OPTIMIZATION TRAJECTORY
//   // =====================================================
//   TGraph* g = new TGraph();
//   int ip=0;

//   for(int i=1;i<=nx;++i)
//     for(int j=1;j<=ny;++j)
//       for(int k=1;k<=nz;++k){
//         double v = h3->GetBinContent(i,j,k);
//         if(v>0) g->SetPoint(ip++,ip,v);
//       }

//   TCanvas c2;
//   g->SetTitle("Optimization trajectory;Scan index;Significance");
//   g->SetLineWidth(2);
//   g->Draw("AL");
//   c2.SaveAs(Form("%s/%s_trajectory.png",outDir,histName));
//   c2.SaveAs(Form("%s/%s_trajectory.pdf",outDir,histName));

//   delete g;
//   f->Close();
// }
