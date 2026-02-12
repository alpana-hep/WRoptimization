//root -l 'StackPlots_multifile.C("Results","T5bbbbZgPred","2200")'
#include <cmath>
#include "MassinforReader.h"
#include "WR_Xsec.h"
namespace fs = std::filesystem;
const int n_pl = 4;
bool logx = false;
//TString legend_text[11] = {"No cuts","skimmed","lep-veto","isotrk-veto","Pho-Pt>20","Njets>=2","Dphi-cut","MET>100","MET>250","ST>300","Pho-pt>100"};
TString legend_text[5] ={"Baseline","leadlep pT>40","leadlep pT>50","lead lep pt>70","leadlep pt>100"};//Other backgrounds","Nonprompt","Z(ll)+jets","t#bar{t} + tW","Total uncertainty"};//,"Z(#nu#nu)+#gamma","#gamma + jets"};//t #bar{t} + #gamma","t #bar{t} + jets", "Z(#nu#nu)+ #gamma", "W(l#nu) + #gamma","W(l#nu) + jets","#gamma + jets"};//,"Failed acceptance","1e CR"};// {"(0#mu,0e) SR","(1#mu,0e) CR","pMSSM_MCMC_106_19786","pMSSM_MCMC_473_54451"};//{"No cuts","skimmed","lep-veto","isotrk-veto","Dphi-cut","MET>250","ST>300","Pho-pt>100"};
//TString legend_text[4] = {"(0#mu,0e) SR","(1#mu,0e) CR","pMSSM_MCMC_106_19786","pMSSM_MCMC_473_54451"};
int line_width[12] = {3,3,3,3,3,3,3,3,2,2,2,2};
int line_style[12] = {1,1,1,1,1,1,1,1,1,1,1,1};
int marker[5]={8, 24,22, 29, 34};
float point_size[5] = {1.1,1.1,1.1,1,1};
// /int line_color[n_pl+1] = {kBlack, kRed, kGreen+2, kBlue, kRed};
// /int line_color[n_pl+1] = {kBlack, kRed, kGreen+2, kBlue, kRed};                                                                               
int line_color[9] = {kBlue,kMagenta,kRed+2,kYellow+2,kBlue+2,kMagenta, kRed+2,9,kCyan+2};//,45,kMagenta,kGray+1,kRed,kBlue+2,kMagenta,kCyan};
int line_color1[9]= {kBlue,kGreen+2,kGray+1,kViolet+2,kGreen-2,kYellow+1,kGray+2,kMagenta,kBlue+2};
int line_color2[9] = {kGreen+2,kBlue,kViolet,kGray,kViolet+2,kGreen-2,kYellow+1,kGray+2,kMagenta};
//int line_color[9] = {kMagenta+2, kGray+2, kRed, kGreen+2, kMagenta, kRed - 3, kBlue + 2 , kCyan + 1 , kGreen + 3 };
vector<int> col={kCyan+1,kGreen,kBlue,kRed,kYellow,kGreen,kCyan,kCyan,kBlue};//kGreen+2,kBlue,kViolet,kGray,kViolet+2,kGreen-2,kYellow+1,kGray+2,kMagenta,kBlue+2,kMagenta,kCyan};
vector<int> Style={1001,1001,1001,1001,1001,1001};
//int line_color[11] = {kPink+1, kRed, kBlue,kGray+1 , kGreen+2, kMagenta, kYellow + 2 , kCyan+3,  kBlue + 2 ,kRed+2,kGreen + 3 };
void decorate(TH1D*,int,int );
 
void decorate(TH1D* hist,int i, int j){

  //  hist->SetLineColor(col[i]);
  // hist->SetFillColor(col[i]);
  // vector<int> col;
  // vector<int> Style;
  // if(j==1){
  //   col={kViolet,kGray+1,kGreen+2,kViolet+2,kGreen-2,kYellow+1,kGray+2,kMagenta,kBlue+2,kMagenta,kCyan};
  //   Style= {3008,1001,3019,3244};
    
  //  }
  // else if(j==2){
  //    col={kBlue,kGreen+2,kGray+1,kViolet+2,kGreen-2,kYellow+1,kGray+2,kMagenta,kBlue+2,kMagenta,kCyan};
  //    Style={1001,3008,1001,3244};
  // }
  // else if(j==3){
  //   col={kGreen+2,kBlue,kViolet,kGray,kViolet+2,kGreen-2,kYellow+1,kGray+2,kMagenta,kBlue+2,kMagenta,kCyan};
  //   Style={3008,1001,3008,1001};
  // }
  //   if(i!=4)
  //     {
  //       hist->SetFillColor(col[i]);

  //       hist->SetFillStyle(Style[i]);
  //     }
  //   else 
  //     {
  //       hist->SetFillColor(kGray+1);

  //       hist->SetFillStyle(1001);
  //       }
    hist->SetLineWidth(3);

  //  if(i<nBG) {                                                                                                                                 
  //hist->SetFillColor(col[i]);
    // if(i!=0)
    //   {
    // 	//	hist->SetFillColor(col[i]);

    //  	hist->SetFillStyle(Style[i]);
    // //   }
    // // else
    // //   {
    // // 	hist->SetFillColor(kGray+2);

    // // 	hist->SetFillStyle(1001);
    // // 	}
    // hist->SetLineWidth(2);
    //}                                                                                                                                           
}

void setLastBinAsOverFlow(TH1D*);
TH1D* setMyRange(TH1D*,double,double);
TH1D* setMyRange(TH1D *h1,double xLow,double xHigh){
  //call it after setting last bin as overflow                                                                                                                               
  double err=0;
  if(xHigh > 13000) return h1;
  if(xLow < -13000) return h1;

  // h1->Print("all");                                                                                                                                                       
  //  h1->GetXaxis()->SetRangeUser(xLow,xHigh);                                                                                                                              
  int nMax=h1->FindBin(xHigh);
  h1->SetBinContent(nMax,h1->IntegralAndError(nMax,h1->GetNbinsX(),err));
  h1->SetBinError(nMax,err);

  //  //cout<<nMax<<endl;                                                                                                                                                      
  //  h1->GetXaxis()->SetRangeUser(xLow,xHigh);                                                                                                                              
  for(int i=nMax+1;i<=h1->GetNbinsX()+1;i++){
    h1->SetBinContent(i,0);
    h1->SetBinError(i,0);
    //    //cout<<":";                                                                                                                                                         
    //h1->GetXaxis()->SetRangeUser(xLow,xHigh);                                                                                                                              
  }
  h1->GetXaxis()->SetRangeUser(xLow,xHigh);
  //cout<<xLow<<"\t"<<xHigh<<"\t"<<"set range"<<endl;
   return h1;

}

TH1D* DrawOverflow(TH1D*);
TH1D* DrawOverflow(TH1D* h,int xmin, int xrange){
    //function to paint the histogram h with an extra bin for overflows
       // This function paint the histogram h with an extra bin for overflows
   UInt_t nx    = h->GetNbinsX()+1;
   Double_t *xbins= new Double_t[nx+1];
   for (UInt_t i=0;i<nx;i++)
     xbins[i]=h->GetBinLowEdge(i+1);
   xbins[nx]=xbins[nx-1]+h->GetBinWidth(nx);
   char *tempName= new char[strlen(h->GetName())+10];
   sprintf(tempName,"%swtOverFlow",h->GetName());
   h->GetXaxis()->SetLimits(xmin,xrange);
   // Book a temporary histogram having ab extra bin for overflows
   TH1D *htmp = new TH1D(tempName, h->GetTitle(), nx, xbins);
   htmp->GetXaxis()->SetRange(xmin,xrange);
   // Reset the axis labels
   htmp->SetXTitle(h->GetXaxis()->GetTitle());
   htmp->SetYTitle(h->GetYaxis()->GetTitle());
   // Fill the new hitogram including the extra bin for overflows
   for (UInt_t i=1; i<=nx; i++)
     htmp->Fill(htmp->GetBinCenter(i), h->GetBinContent(i));
   // Fill the underflows
   htmp->Fill(h->GetBinLowEdge(1)-1, h->GetBinContent(0));
   // Restore the number of entries
   htmp->SetEntries(h->GetEntries());
   // FillStyle and color
   // htmp->SetFillStyle(h->GetFillStyle());
   // htmp->SetFillColor(h->GetFillColor());
   return htmp;
}
void setLastBinAsOverFlow(TH1D* h_hist){
  double lastBinCt =h_hist->GetBinContent(h_hist->GetNbinsX()),overflCt =h_hist->GetBinContent(h_hist->GetNbinsX()+1);
  double lastBinErr=h_hist->GetBinError(h_hist->GetNbinsX()),  overflErr=h_hist->GetBinError(h_hist->GetNbinsX()+1);

  if(lastBinCt!=0 && overflCt!=0)
    lastBinErr = (lastBinCt+overflCt)* (sqrt( ((lastBinErr/lastBinCt)*(lastBinErr/lastBinCt)) + ((overflErr/overflCt)*(overflErr/overflCt)) ) );

  else if(lastBinCt==0 && overflCt!=0)
    lastBinErr = overflErr;
  else if(lastBinCt!=0 && overflCt==0)
    lastBinErr = lastBinErr;
  else lastBinErr=0;

  lastBinCt = lastBinCt+overflCt;
  h_hist->SetBinContent(h_hist->GetNbinsX(),lastBinCt);
  h_hist->SetBinError(h_hist->GetNbinsX(),lastBinErr);
  //cout<<lastBinCt<<"\t"<<"Last bin values"<<endl;

}


void generate_1Dplot(vector<TGraph*> hist, vector<TGraph*> hist_ratio, char const *tag_name="",char const *xlabel="",char const *ylabel="", float energy=-1, int rebin=-1,double ymin=0,double ymax=0,double xmin=0,double xmax=0, char const *leg_head="",  bool normalize=false, bool log_flag=true, bool DoRebin=false, bool save_canvas=true,  vector<string> legend_texts={"nil"}, char const *legend_title="", TString model=""){  

  //cout<<" inside generate 1D plot "<<"\t"<<legend_title<<"\t"<<endl;
  TCanvas *canvas_n1 =      new TCanvas(tag_name, tag_name,1500,1000);
  canvas_n1->Range(-60.25,-0.625,562.25,0.625);
  canvas_n1->SetFillColor(0);
  canvas_n1->SetBorderMode(0);
  canvas_n1->SetBorderSize(2);
  canvas_n1->SetTopMargin(0.07);
  canvas_n1->SetRightMargin(0.035);
  canvas_n1->SetLeftMargin(0.13);
  canvas_n1->SetBottomMargin(0.13);
  // auto *pad_1 = new TPad("pad_1","pad_1",0.,0.0,1.,0.32); pad_1->Draw();
  // pad_1->SetTopMargin(0.04);
  // pad_1->SetBottomMargin(0.33);
  // pad_1->SetRightMargin(0.035);
  // pad_1->SetLeftMargin(0.13);
  // auto *p1 = new TPad("p1","p1",0.,0.32,1.,1.);  p1->Draw();
  // p1->SetBottomMargin(0.026);
  // p1->SetRightMargin(0.035);
  // p1->SetLeftMargin(0.13);
  // p1->SetTopMargin(0.1);
  //   p1->cd();
  THStack *hs_var=new THStack("var_Stack","");
  gStyle->SetOptStat(1111111);
       //   gStyle->SetOptStat(0);
       //double pvt_x_min = 0.6;
  double pvt_x_min = 0.75;
  double pvt_x_max = 0.99;
  double pvt_y_min = 0.9;
  //double pvt_dely = 0.18;
  double pvt_dely = 0.15;
  gStyle->SetOptStat(0);
  gROOT->ForceStyle();
  //gStyle->SetOptFit(0);
  vector<TString> legName;
  //TLegend *legend = new TLegend(0.65,0.95,0.99,0.75);
  //  std::string leg_head_str = ;
  double x = 0.15;
  double y = 0.90;
  TLegend *legend;
  //legend = new TLegend(0.60,0.88,0.98,0.72);  
  legend = new TLegend(0.15,0.7,0.55,0.9);  
  legend->SetTextSize(0.035);
  legend->SetLineColor(kWhite);
  legend->SetNColumns(2);
  char* lhead = new char[100];
 //cout<<"before legend fixing "<<endl;

  sprintf(lhead,"%s ",leg_head);
 auto  legend1 = new TLegend(0.65,0.86,0.9,0.9);
  legend1->SetTextSize(0.035);
  legend1->SetLineColor(kWhite);
  legend1->SetNColumns(2);

  legend1->SetHeader(lhead);

  legend->SetHeader(legend_title);
  legend->SetLineColor(kWhite);
  //cout<<"after legend fixing "<<endl;
  TLegendEntry* leg_entry[20];
  float x_label_size = 0.045;
  //  double ymin = 100000.0;
  //double ymax = 0.0;
  double xrange = xmax;
  // float energy = energyy;
  vector<TGraph*> hist_list_temp;
  TMultiGraph* mg = new TMultiGraph();
  //cout<<" hist.size() = "<<hist.size()<<endl;
  for(int i =0;i<(int)hist.size(); i ++) {
    // if(DoRebin) {
    //  hist.at(i)->Rebin(2);

    // }
    //    hist.at(i)= setLastBinAsOverFlow(hist.at(i),xrange);
     

    //    normalize = true;
    if(normalize) {
      hist.at(i)->Scale(1.0/hist.at(i)->Integral());
      hist.at(i)->GetYaxis()->SetTitle("Normalized");
    }
    else {
      hist.at(i)->GetYaxis()->SetTitle("#frac{#epsilon}{(2.5+#sqrt{B}+#sigma_{B}}");
    }
     hist.at(i)->GetXaxis()->SetTitle(xlabel);
    //   hist.at(i)->GetXaxis()->SetRangeUser(xmin,xrange+4);
     //     //cout<<i<<"\t"<<"oinside loop "<<endl;
    hist.at(i)->SetLineWidth(line_width[i]);
    // if(i>3){
    // hist.at(i)->SetLineStyle(line_style[i-4]);
  
    // hist.at(i)->SetLineColor(line_color[i-4]);
    // }
    // else
    //   {
    hist.at(i)->SetLineColor(col[i]);
	//hist.at(i)->SetFillColor(col[i]);
	//}
    //    //cout<<i<<"\t"<<"oinside loop "<<endl;

    hist.at(i)->SetTitle(" ");
    hist.at(i)->GetXaxis()->SetTitleSize(0.05);
    hist.at(i)->GetXaxis()->SetLabelSize(0.05);
    hist.at(i)->GetXaxis()->SetLabelSize(0.0450);
    hist.at(i)->GetYaxis()->SetTitleSize(0.05);
    hist.at(i)->GetYaxis()->SetLabelSize(0.05);
    hist.at(i)->GetYaxis()->SetTitleOffset(1.1);
    hist.at(i)->GetXaxis()->SetTitleOffset(1.1);
    hist.at(i)->GetYaxis()->SetLabelSize(x_label_size);
    //    hist.at(i)->SetLineColor(line_color[i]);
    hist.at(i)->SetTitle(" ");
    //
    hist.at(i)->GetXaxis()->SetTitleSize(0.04);
    hist.at(i)->GetYaxis()->SetTitleSize(0.04);
    hist.at(i)->GetYaxis()->SetLabelSize(0.04);
    hist.at(i)->GetYaxis()->SetTitleOffset(1.2);
    //    decorate(hist.at(i),i, 0);
    hist.at(i)->SetMarkerSize(4);
    hist.at(i)->SetMarkerStyle(20);
    //    mg->Add(hist.at(i));
    //    hist.at(i)->SetMarkerColor(line_color[i]);
    //new ones
    // hist.at(i)->GetXaxis()->SetTitleSize(0.08);
    // hist.at(i)->GetXaxis()->SetLabelSize(0.06);

    // hist.at(i)->GetYaxis()->SetTitleSize(0.07);
    //hist.at(i)->GetYaxis()->SetLabelSize(0.06);

    // hist.at(i)->GetXaxis()->SetTitleOffset(3);
    // hist.at(i)->GetXaxis()->SetLabelOffset(1.6);

    // hist.at(i)->GetYaxis()->SetTitleOffset(0.9);

    // //decorate(hist.at(i),i, which_Lept);
    // hist.at(i)->GetYaxis()->SetNdivisions(506);
    // hist.at(i)->GetXaxis()->SetTitle(title);
    
    // if(DoRebin) {
    //  hist.at(i)->Rebin(2);
    //   //hist.at(i)->Rebin(1);
    // }

  //     double lastBinCt =hist.at(i)->GetBinContent(hist.at(i)->GetNbinsX()),overflCt =hist.at(i)->GetBinContent(hist.at(i)->GetNbinsX()+1);
  // double lastBinErr=hist.at(i)->GetBinError(hist.at(i)->GetNbinsX()),  overflErr=hist.at(i)->GetBinError(hist.at(i)->GetNbinsX()+1);
  // if(lastBinCt!=0 && overflCt!=0)
  //   lastBinErr = (lastBinCt+overflCt)* (sqrt( ((lastBinErr/lastBinCt)*(lastBinErr/lastBinCt)) + ((overflErr/overflCt)*(overflErr/overflCt)) ) );

  // else if(lastBinCt==0 && overflCt!=0)
  //   lastBinErr = overflErr;
  // else if(lastBinCt!=0 && overflCt==0)
  //   lastBinErr = lastBinErr;
  // else lastBinErr=0;

  // lastBinCt = lastBinCt+overflCt;
  // hist.at(i)->SetBinContent(hist.at(i)->GetNbinsX(),lastBinCt);
  // hist.at(i)->SetBinError(hist.at(i)->GetNbinsX(),lastBinErr);
  //  hist.at(i)->GetXaxis()->SetRange(1, hist.at(i)->GetNbinsX() + 1);
    /* hist.at(i)->GetXaxis()->SetRangeUser(x_min[energy],x_max[energy]); */
    //    hist.at(i)= DrawOverflow(hist.at(i));
    legName.push_back(hist.at(i)->GetName());
    // if(i>3 && i!=8 ){
    leg_entry[i] = legend->AddEntry(hist.at(i),legend_texts[i].c_str(),"l");
    // }
    // else if (i==8){
    //   //      hist.at(i)->SetLineColor(kGray+6);
    //   leg_entry[i] = legend1->AddEntry(hist.at(i),legend_text[4],"f");
    //   //       leg_entry[i]->SetTextColor(hist.at(i)->GetLineColor()+1);
    // }
    // else
    //   leg_entry[i] = legend1->AddEntry(hist.at(i),legend_text[i],"f"); 
    leg_entry[i]->SetTextColor(hist.at(i)->GetLineColor());
    // if(i==0 || i==4)
    //   leg_entry[i]->SetTextColor(hist.at(i)->GetLineColor()+1);
    // if(i==8)
    //   leg_entry[i]->SetTextColor(kGray+4);
    // if(hist.at(i)->GetMaximum() > ymax) ymax = hist.at(i)->GetMaximum();
    // if(hist.at(i)->GetMinimum() < ymin) ymin = hist.at(i)->GetMinimum();
    // hist.at(i)= setMyRange(hist.at(i),xmin,xmax+4);
    //setLastBinAsOverFlow(hist.at(i));
    //    hist.at(i)->GetXaxis()->SetRangeUser(xmin,xrange+4);

    hist.at(i)->SetMarkerColorAlpha(col[i],0.99);
    hist.at(i)->SetMarkerSize(1.5);
    hist.at(i)->SetMarkerStyle(marker[i]);
    hist.at(i)->SetLineColor(col[i]);
    hist.at(i)->SetLineStyle(1);
    hist.at(i)->SetLineWidth(2);

    hist.at(i)->GetXaxis()->SetTitleSize(1);
    hist.at(i)->GetXaxis()->SetLabelSize(1);
    
    hist.at(i)->GetYaxis()->SetTitleSize(1);
    hist.at(i)->GetYaxis()->SetLabelSize(1.5);
     mg->Add(hist.at(i));

  }
  if(ymin == 0.0) ymin = 1e-5;
  if(ymin<0.0) ymin = 1e-4;
  //  if(ymax<=10) ymax=10;
  for(int i = 0;i<(int)hist.size(); i++) {
    if(!normalize) {
      if(model.Contains("TChiWG") || model.Contains("T6ttZg") || model.Contains("TChiNG") || model.Contains("WGJets") || model.Contains("WlnuJets") || model.Contains("ttbarG")|| model.Contains("ttbarJets") || model.Contains("GJets") || model.Contains("ZnunuGJets") ) hist.at(i)->GetYaxis()->SetRangeUser(0.01,1000*ymax);
      else       hist.at(i)->GetYaxis()->SetRangeUser(ymin,0.05);    }
    else
      {  hist.at(i)->GetYaxis()->SetRangeUser(0.00001,5.0);
	//	hist.at(i)->GetXaxis()->SetRangeUser(0,xmax_[i]);
      }
    //    p1->SetGrid();
    // if(i==0)
    //   hist.at(i)->Draw("hist ");
    // else 
    //    hist.at(i)->Draw("hist sames ");
    // else
    //   if(i<=3)
    // 	hs_var->Add(hist.at(i));
    // hs_var->SetMinimum(0.01);
    // hs_var->SetMaximum(ymax*1000);
    //gPad->SetLogu
    //    //cout<<"i Alps "<<i<<endl;
    // if(i>=0) hist.at(i)->Draw("hist ");
    // else hist.at(i)->Draw("hist sames");
	
  }
  mg->GetXaxis()->SetTitle(xlabel);
  mg->GetYaxis()->SetTitle("#frac{#epsilon}{(2.5+#sqrt{B}+#sigma_{B}}");

  
    // mg->GetXaxis()->SetTitleSize(0.08);
    // mg->GetXaxis()->SetLabelSize(0.05);

    // mg->GetYaxis()->SetTitleSize(0.075);
    // mg->GetYaxis()->SetLabelSize(0.05);

    // mg->GetXaxis()->SetTitleOffset(0.8);
    // mg->GetYaxis()->SetTitleOffset(0.8);
  mg->GetXaxis()->SetTitleSize(0.04);
    mg->GetXaxis()->SetLabelSize(0.04);

    mg->GetYaxis()->SetTitleSize(0.04);
    mg->GetYaxis()->SetLabelSize(0.04);

    mg->GetXaxis()->SetTitleOffset(1.1);
    //mg->GetXaxis()->SetLabelOffset(0);

    mg->GetYaxis()->SetTitleOffset(1.1);

    //  mg->GetXaxis()->SetRangeUser(50,150);
  mg->SetMinimum(0.0);
  mg->SetMaximum(ymax);
  mg->Draw("ALP");


  legend->Draw();

  legend1->Draw();


  if(log_flag) {
    //      gPad->SetLogy();
    }
  // if(logx)
  //   gPad->SetLogx();
  gPad->Update(); 
  TLatex* textOnTop = new TLatex();
  //new
  textOnTop->SetTextSize(0.04);
  //  textOnTop->DrawLatexNDC(0.13,0.965,"CMS #it{#bf{Simulation Preliminary}}");

  char* en_lat = new char[500];
  textOnTop->SetTextSize(0.03);
  float inlumi=energy;
  sprintf(en_lat,"#bf{%0.2f fb^{-1} (13 TeV)}",inlumi);
  textOnTop->DrawLatexNDC(0.78,0.95,en_lat);

  double maxs = hist_ratio.at(1)->GetMaximum();
  gPad->Modified();
  char* canvas_name = new char[1000];
  //c->Print(canvas_name);
  
  if(save_canvas) {
    sprintf(canvas_name,"%s.png",tag_name);//.png",tag_name);//_wnormalize.png",tag_name);
     canvas_n1->SaveAs(canvas_name);   
     sprintf(canvas_name,"%s.pdf",tag_name);
    canvas_n1->SaveAs(canvas_name);   
  }
  
}
struct FitResult {
    double chi2;
    int ndf;
    double pval;
    double modelErr;
    double backgroundYield;
    double statErr;
    TH1D* fittedHist; 
};
double expDecreasing(double* x, double* p) {
  return p[0] * std::exp(-p[1] * x[0]);
}

// double expDecreasing(double x, double a, double b) {
//   return a * std::exp(-b * x);
// }

// struct BkgEstimate {
//   double B;           // background yield in signal region
//   double statErr;     // statistical uncertainty
//   double modelErr;    // modeling uncertainty
//   bool   valid;       // sanity flag
// };

// BkgEstimate estimateBackgroundFromSidebands(
//     TH1* hb,
//     double mean,
//     double sigma,
//     int srSigma,        // signal window: ± srSigma * sigma
//     int fitSigma,       // fit window: ± fitSigma * sigma
//     int minSideBins = 5 // minimum bins required in sidebands
// ) {
//   BkgEstimate out;
//   out.valid = true;

//   if (!hb || sigma <= 0) {
//     out.valid = false;
//     return out;
//   }

//   // -------------------------
//   // Define regions
//   // -------------------------
//   double srMin  = mean - srSigma  * sigma;
//   double srMax  = mean + srSigma  * sigma;
//   double fitMin = mean - fitSigma * sigma;
//   double fitMax = mean + fitSigma * sigma;

//   int bSRmin  = hb->FindBin(srMin);
//   int bSRmax  = hb->FindBin(srMax);
//   int bFitMin = hb->FindBin(fitMin);
//   int bFitMax = hb->FindBin(fitMax);

//   // -------------------------
//   // Build sideband histogram
//   // -------------------------
//   TH1D* hb_sb = (TH1D*)hb->Clone("hb_sidebands");
//   hb_sb->SetDirectory(nullptr);

//   int nSideBins = 0;
//   double sideIntegral = 0.0;

//   for (int ib = bFitMin; ib <= bFitMax; ++ib) {
//     double x = hb->GetBinCenter(ib);
//     if (x >= srMin && x <= srMax) {
//       hb_sb->SetBinContent(ib, 0.0);
//       hb_sb->SetBinError(ib, 0.0);
//     } else {
//       sideIntegral += hb->GetBinContent(ib);
//       if (hb->GetBinContent(ib) > 0)
//         ++nSideBins;
//     }
//   }

//   // -------------------------
//   // Checkpoint 1: sidebands populated?
//   // -------------------------
//   if (nSideBins < minSideBins || sideIntegral <= 0) {
//     std::cout << "[BKG CHECK] Insufficient sideband statistics\n";
//     out.valid = false;
//     delete hb_sb;
//     return out;
//   }

//   // -------------------------
//   // Fit sidebands
//   // -------------------------
//   TF1* bkgFit = new TF1("bkgFit", "expo", fitMin, fitMax);
//   int fitStatus = hb_sb->Fit(bkgFit, "Q0");
//   double chi2 = bkgFit->GetChisquare();
//   int ndf = bkgFit->GetNDF();
//   double pval = TMath::Prob(chi2, ndf);

//   if (pval < 0.01) {
//     std::cout << "[BKG WARNING] Poor fit quality: p = "
//               << pval << std::endl;
//   }


//   // -------------------------
//   // Checkpoint 2: fit status
//   // -------------------------
  
//   if (fitStatus != 0 || bkgFit->GetNDF() <= 0) {
//     std::cout << "[BKG CHECK] Background fit failed\n";
//     out.valid = false;
//     delete hb_sb;
//     delete bkgFit;
//     return out;
//   }

//   // -------------------------
//   // Background yield in SR
//   // -------------------------
//   double statErr = 0.0;
//   double B = hb->IntegralAndError(bSRmin, bSRmax, statErr);

//   // -------------------------
//   // Checkpoint 3: non-zero background
//   // -------------------------
//   if (B <= 0) {
//     std::cout << "[BKG CHECK] Zero background in signal region\n";
//     out.valid = false;
//     delete hb_sb;
//     delete bkgFit;
//     return out;
//   }

//   // -------------------------
//   // Modeling uncertainty propagation
//   // -------------------------
//   double modelErr2 = 0.0;

//   for (int ib = bSRmin; ib <= bSRmax; ++ib) {
//     double x  = hb->GetBinCenter(ib);
//     double dx = hb->GetBinWidth(ib);

//     double dy2 = 0.0;
//     for (int ip = 0; ip < bkgFit->GetNpar(); ++ip) {
//       double dpi = bkgFit->GetParError(ip);
//       double dfdp = bkgFit->GradientPar(ip, &x);
//       dy2 += (dfdp * dpi) * (dfdp * dpi);
//     }
//     modelErr2 += dy2 * dx * dx;
//   }

//   double modelErr = std::sqrt(modelErr2);

//   // -------------------------
//   // Checkpoint 4: relative uncertainty sanity
//   // -------------------------
//   double relModel = modelErr / B;
//   if (relModel > 1.0 || relModel < 0.01) {
//     std::cout << "[BKG CHECK] Suspicious modeling uncertainty: "
//               << relModel << std::endl;
//   }

//   // -------------------------
//   // Final assignment
//   // -------------------------
//   out.B        = B;
//   out.statErr  = statErr;
//   out.modelErr = modelErr;

//   delete hb_sb;
//   delete bkgFit;

//   return out;
// }
// Perform fit and save histogram + chi2 info
double computeModelingUncertainty(
    TF1* fit,
    const TMatrixDSym& cov,
    TH1* h,
    int binMin,
    int binMax
) {
  if (!fit || cov.GetNrows() < 2)
    return 0.0;

  double a = fit->GetParameter(0);
  double b = fit->GetParameter(1);

  double var = 0.0;

  for (int ib = binMin; ib <= binMax; ++ib) {
    double x  = h->GetBinCenter(ib);
    double dx = h->GetBinWidth(ib);

    double expbx = std::exp(-b * x);

    // Derivatives                                                                                                                                                                                                 
    double dfdA = expbx;
    double dfdB = -a * x * expbx;

    // Variance with covariance term                                                                                                                                                                               
    double sigma2 =
        dfdA * dfdA * cov(0,0) +
        dfdB * dfdB * cov(1,1) +
        2.0 * dfdA * dfdB * cov(0,1);

    // Integrate over bin width                                                                                                                                                                                    
    var += sigma2 * dx * dx;
  }

  return std::sqrt(var);
}

FitResult fitAndSaveBackground(TH1D* h, int binMin, int binMax, const std::string& outputFileName) {
    FitResult result;

    // Step 1: Create fit function
    TF1* fit = new TF1("expFit", expDecreasing, h->GetBinCenter(binMin), h->GetBinCenter(binMax), 2);
    fit->SetParameters(h->GetBinContent(binMin), 0.001);
    TFitResultPtr fitRes = h->Fit(fit, "RQS");  // S = store fit result
    if (fitRes.Get() == nullptr || fitRes->IsEmpty()) {
      result.modelErr = 0.0;
      return result;
    }
    TMatrixDSym cov = fitRes->GetCovarianceMatrix();

    // Step 2: Fit sideband
    //    h->Fit(fit, "RQS"); // Quiet, do not draw

    // Step 3: Extract covariance
    //TMatrixDSym cov = fit->GetCovarianceMatrix();

    // Step 4: Compute statistics
    result.statErr = 0.0;
    result.backgroundYield = h->IntegralAndError(binMin, binMax, result.statErr);
    result.modelErr = computeModelingUncertainty(fit, cov, h, binMin, binMax);

    // Step 5: Chi2 / NDF / p-value
    result.chi2 = fit->GetChisquare();
    result.ndf  = fit->GetNDF();
    result.pval = TMath::Prob(result.chi2, result.ndf);

    // Step 6: Save fitted histogram
    result.fittedHist = (TH1D*)h->Clone("fittedBkg");
    result.fittedHist->Reset();
    for (int ib = binMin; ib <= binMax; ++ib) {
        double x = h->GetBinCenter(ib);
        result.fittedHist->SetBinContent(ib, fit->Eval(x));
        result.fittedHist->SetBinError(ib, 0); // Could store model uncertainty if desired
    }

    // Step 7: Save to ROOT file
    TFile outFile(outputFileName.c_str(), "RECREATE");
    h->Write("dataHist");
    result.fittedHist->Write("fitHist");
    outFile.Close();

    delete fit; // avoid memory leak

    return result;
}
struct FoMResult {
  double value;
  double error;
  bool   valid;
};

FoMResult errorOnRatio(
    double S,            // signal yield / efficiency
    double S_err,        // uncertainty on signal
    double B,            // background yield
    double statErr,      // statistical error on B (≈ sqrt(B))
    double modelErr,     // modeling uncertainty on B (absolute)
    double baseConstant  // e.g. 1.5
) {
  FoMResult out;
  out.valid = true;

  if (B <= 0.0 || S <= 0.0) {
    out.valid = false;
    out.value = 0.0;
    out.error = 0.0;
    return out;
  }

  double sqrtB = std::sqrt(B);
  double denom = baseConstant + sqrtB + modelErr;

  if (denom <= 0.0) {
    out.valid = false;
    out.value = 0.0;
    out.error = 0.0;
    return out;
  }

  double Z = S / denom;

  // Total background uncertainty
  double sigmaB_tot =
      std::sqrt(statErr * statErr + modelErr * modelErr);

  // Partial derivatives
  double dZ_dS = 1.0 / denom;
  double dZ_dB = -0.5 * S / (sqrtB * denom * denom);

  double sigmaZ = std::sqrt(
      std::pow(dZ_dS * S_err, 2) +
      std::pow(dZ_dB * sigmaB_tot, 2)
  );

  out.value = Z;
  out.error = sigmaZ;
  return out;
}

// struct BkgEstimate {
//   double B;          // background yield in signal window
//   double statErr;    // statistical uncertainty (from histogram)
//   double modelErr;   // modeling uncertainty (from fit)
// };

// BkgEstimate estimateBackgroundFromSidebands(
//     TH1* hb,
//     double mean,
//     double sigma,
//     int sigmaRange,
//     TF1* bkgFuncTemplate   // e.g. new TF1("bkg","expo",xmin,xmax)
// ) {
//   BkgEstimate out{0.0, 0.0, 0.0};

//   double wmin = mean - sigmaRange * sigma;
//   double wmax = mean + sigmaRange * sigma;

//   int bmin = hb->FindBin(wmin);
//   int bmax = hb->FindBin(wmax);

//   // -------------------------
//   // 1. Build sideband histogram
//   // -------------------------
//   TH1D* hb_sb = (TH1D*)hb->Clone("hb_sidebands");
//   hb_sb->SetDirectory(nullptr);

//   for (int ib = bmin; ib <= bmax; ++ib)
//     hb_sb->SetBinContent(ib, 0.0);

//   // -------------------------
//   // 2. Fit sidebands
//   // -------------------------
//   TF1* bkgFit = (TF1*)bkgFuncTemplate->Clone("bkgFit");
//   hb_sb->Fit(bkgFit, "Q0");  // quiet, no draw

//   // -------------------------
//   // 3. Background yield in SR
//   // -------------------------
//   double statErr = 0.0;
//   double B = hb->IntegralAndError(bmin, bmax, statErr);

//   out.B       = B;
//   out.statErr = statErr;

//   // -------------------------
//   // 4. Modeling uncertainty
//   // -------------------------
//   double modelErr2 = 0.0;

//   for (int ib = bmin; ib <= bmax; ++ib) {
//     double x  = hb->GetBinCenter(ib);
//     double dx = hb->GetBinWidth(ib);

//     double y  = bkgFit->Eval(x);

//     double dy2 = 0.0;
//     for (int ip = 0; ip < bkgFit->GetNpar(); ++ip) {
//       double dpi = bkgFit->GetParError(ip);
//       double dfdpi = bkgFit->GradientPar(ip, &x);
//       dy2 += (dfdpi * dpi) * (dfdpi * dpi);
//     }

//     modelErr2 += dy2 * dx * dx;
//   }

//   out.modelErr = std::sqrt(modelErr2);

//   delete hb_sb;
//   delete bkgFit;

//   return out;
// }
double computeSignificance(TH1D* hs,TH1D* hb,double mean,double sigma,double integral,string methodSignif,int sigmaRange) {
  double wmin = mean - sigmaRange * sigma;
  double wmax = mean + sigmaRange * sigma;

  int b1s = hs->FindBin(wmin);
  int b2s = hs->FindBin(wmax);
                                                                                                                                                               
    int b1b = hb->FindBin(wmin);                                                                                                                                                                                
    int b2b = hb->FindBin(wmax);  
  // Signal efficiency
  double S_err;
  double S = hs->IntegralAndError(b1s, b2s,S_err);
  // -------------------------
  // Background estimate
  // -------------------------
  FitResult FitResults = fitAndSaveBackground(hb,b1b,b2b, "out.root");
//   TF1* expo = new TF1("expo","expo",
//                       hb->GetXaxis()->GetXmin(),
//                       hb->GetXaxis()->GetXmax());

// BkgEstimate bkg =  estimateBackgroundFromSidebands(
//     hb,
//     mean,
//     sigma,
//     /* srSigma  */ 2,
//     /* fitSigma */ 4
//   );

// if (!bkg.valid) {
//   return 0.0; // or skip this cut point
// }
 double B = FitResults.backgroundYield;
 double sigmaB = std::sqrt(FitResults.statErr * FitResults.statErr + FitResults.modelErr * FitResults.modelErr)/B;

  cout << "Background = " << B
       << " ± " << FitResults.statErr
       << " (stat)"
       << " ± " << FitResults.modelErr
       << " (model)" << endl;

  cout << "Signal efficiency = " << S << endl;

  auto outFOMresults = errorOnRatio(S, S_err,B,FitResults.statErr, FitResults.modelErr, 1.5);
  // -------------------------
  // Figure of merit
  // -------------------------
  return outFOMresults.value, outFOMresults.error;
  //S / (2.5 + std::sqrt(B) + sigmaB);
}

// double computeSignificance(TH1* hs, TH1* hb, double mean, double sigma, double integral, string methodSignif, int sigmaRange) {

//     double wmin = mean - sigmaRange * sigma;
//     double wmax = mean + sigmaRange * sigma;

//     int b1s = hs->FindBin(wmin);
//     int b2s = hs->FindBin(wmax);
//     int b1b = hb->FindBin(wmin);
//     int b2b = hb->FindBin(wmax);
//     double S = hs->Integral(b1s, b2s)/integral;
//     double Berr = 0.0;
//     double B = hb->IntegralAndError(b1b, b2b, Berr);
//     if(methodSignif.find("true") != string::npos)
//       {
// 	double S = hs->Integral()/integral;
// 	double B = hb->IntegralAndError(0,hb->GetNbinsX(),Berr);
//       }
//     //    if (B == 0) return 0;
//     cout << "Background = " << B << " ± " <<Berr<<"\t"<<b1b<<"\t"<<b2b<<endl;
//     cout<< "Signal = "<< hs->Integral(b1s, b2s) << " Efficiency  = " <<S<<endl;
//     cout<< " total integral = "<<hs->Integral()<<"\t"<<"Background =  "<<hb->Integral()<<"\t"<<wmin<<"\t"<<wmax<<"\t"<<b1s<<"\t"<<b2s<<"\t"<<b1b<<"\t"<<b2b<<endl;
//     cout<<"Mean : "<<mean<<"\t"<<" Sigma : "<<sigma<<endl;
//     // std::cout << "Sumw2N = " << hb->GetSumw2N() << std::endl;
//     // std::cout << "NbinsX = " << hb->GetNbinsX() << std::endl;
//     // std::cout << "Entries = " << hb->GetEntries() << std::endl;
//     // for (int i = 50; i <= 112; ++i) {
//     //   std::cout
//     // 	<< "bin " << i
//     // 	<< " x=[" << hs->GetXaxis()->GetBinLowEdge(i)
//     // 	<< "," << hs->GetXaxis()->GetBinUpEdge(i) << "]"
//     // 	<< " content=" << hs->GetBinContent(i)
//     // 	<< std::endl;
//     // }

//     return S / (2.5+sqrt(B)+Berr);
// }
const int nfiles=100,nBG=6;                                                                                                                                                
TFile *f[nfiles];
TFile *f1[nfiles];
enum class RegionMode {
  Resolved_Pt,
  Resolved_Mll,
  Resolved_Minv,
  Resolved_MllVsMinv,
  Boosted_Pt,
  Boosted_Mll,
  Boosted_Minv,
  Boosted_MllVsMinv,
  Boosted_AK8
};
struct Region {
  std::string name;

  int leadlep_pt   = -1;
  int subleadlep_pt = -1;

  int ak4jet_pt = -1;
  int ak8jet_pt = -1;

  int mll  = -1;
  int minv = -1;

  int ak8_lsf = -1;
  int ak8_msd = -1;
};
std::vector<Region>
buildRegions(RegionMode mode,
             const std::vector<int>& leadlep_pts,
             const std::vector<int>& subleadlep_pts,
             const std::vector<int>& ak4jet_pts,
             const std::vector<int>& ak8jet_pts,
             const std::vector<int>& mll_cuts,
             const std::vector<int>& minv_w_cuts,
             const std::vector<int>& ak8lsf_cuts,
             const std::vector<int>& ak8msd_cuts)
{
  std::vector<Region> regions;
  auto lepLoop = [&](auto&& body) {
    for (int lep : leadlep_pts) {
      for (int sublep : subleadlep_pts) {
        if (sublep > lep) continue;
        body(lep, sublep);
      }
    }
  };

  // ---------------- RESOLVED ----------------
  if (mode == RegionMode::Resolved_Pt) {
    lepLoop([&](int lep, int sublep) {
      for (int ak4 : ak4jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak4jet_pt     = ak4;

        r.name =
          "wr_mumu_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak4jet"   + std::to_string(ak4);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::Resolved_Mll) {
    lepLoop([&](int lep, int sublep) {
      for (int mll : mll_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.mll           = mll;

        r.name =
          "wr_mumu_resolved_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_mll" + std::to_string(mll);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::Resolved_Minv) {
    lepLoop([&](int lep, int sublep) {
      for (int minv : minv_w_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.minv          = minv;

        r.name =
          "wr_mumu_resolved_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::Resolved_MllVsMinv) {
    for (int mll : mll_cuts) {
      for (int minv : minv_w_cuts) {
        if (mll > minv) continue;

        Region r;
        r.mll  = mll;
        r.minv = minv;

        r.name =
          "wr_mumu_resolved_sr_baseline_mll" + std::to_string(mll) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    }
  }

  // ---------------- BOOSTED ----------------
else if (mode == RegionMode::Boosted_Pt) {
    lepLoop([&](int lep, int sublep) {
      for (int ak8 : ak8jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak8jet_pt     = ak8;

        r.name =
          "wr_mumu_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak8jet"   + std::to_string(ak8);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::Boosted_Mll) {
    lepLoop([&](int lep, int sublep) {
      for (int mll : mll_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.mll           = mll;

        r.name =
          "wr_mumu_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_mll" + std::to_string(mll);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::Boosted_Minv) {
    lepLoop([&](int lep, int sublep) {
      for (int minv : minv_w_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.minv          = minv;

        r.name =
          "wr_mumu_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::Boosted_MllVsMinv) {
    for (int mll : mll_cuts) {
      for (int minv : minv_w_cuts) {
	  Region r;
        r.mll  = mll;
        r.minv = minv;

        r.name =
          "wr_mumu_boosted_sr_baseline_mll" + std::to_string(mll) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    }
  }

  else if (mode == RegionMode::Boosted_Pt) {
    lepLoop([&](int lep, int sublep) {
      for (int ak8 : ak8jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak8jet_pt     = ak8;

        r.name =
          "wr_mumu_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak8jet"   + std::to_string(ak8);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::Boosted_AK8) {
    for (int lsf : ak8lsf_cuts) {
      for (int msd : ak8msd_cuts) {
        for (int ak8 : ak8jet_pts) {
          Region r;
          r.ak8_lsf  = lsf;
          r.ak8_msd  = msd;
          r.ak8jet_pt = ak8;

          r.name =
            "wr_mumu_boosted_sr_baseline_LSF" + std::to_string(lsf) +
            "_MSD" + std::to_string(msd) +
            "_ak8jet" + std::to_string(ak8);
	  cout<<r.name<<endl;
          regions.push_back(r);
        }
      }
    }
  }

  return regions;
}
enum class ScanType {
  LepPt_SublepPt_JetPt,  // 3D
  Mll_resolved,
  Mll_boosted,
  Minv_resolved,
  Minv_boosted,
  AK8,
  Mll_Minv_resolved,
  Mll_Minv_boosted// 2D
};

struct ScanConfig {
  ScanType type;
  std::string title;
  std::vector<int>* xvals;
  std::vector<int>* yvals;
  std::vector<int>* zvals;   // nullptr for 2D
  std::string xlabel;
  std::string ylabel;
  std::string zlabel;
};

auto findBin = [](const std::vector<int>& v, int val) {
  auto it = std::find(v.begin(), v.end(), val);
  return (it == v.end()) ? -1 : std::distance(v.begin(), it) + 1;
};

void oneDPlots_multifile(string pathname, string regions_str, string variableScan, string gluino_m, string model, string xTitle, string outfilename, double ymaxx, double xmaxx,double yminn,double xminn, string pngname, string methodSignif, int sigmaRange)
{
  LoadWRXsec();
  MassInfoReader reader("wr_gauss_fits_mumu_boosted_sr_baseline.txt");
  MassInfoReader reader_resolved("wr_gauss_fits_mumu_resolved_sr_baseline.txt");
  char* hname = new char[200];
  sprintf(hname,"optimization_scan_%s.csv",pngname.c_str());
  std::ofstream csvFile(hname);
  csvFile << "RegionName,LeadPt,SubleadPt,Minv,Significance\n";
  char* hname1 = new char[200];
  char* hname2 = new char[200];
  char* hist_name  = new char[200];
  char* hist_name1 = new char[200];
  char* hist_name2 = new char[200];
  char* hist_name3 = new char[200];
  char* hist_name4 = new char[200];
  char* hist_name5 = new char[200];
  char* hist_name6 = new char[200];
  char* hist_name7 = new char[200];
  char* full_path = new char[2000];
  char* full_path1 = new char[2000];
  char* full_path2 = new char[2000];
  char* path2 = new char[2000];
  char* title= new char[2000];
  //string filetag;//=new char[20000];                                                                                                                                                                   
  char* full_path3 = new char[2000];
  char* full_path4 = new char[2000];
  char* full_path5 = new char[2000];
  char* full_path6 = new char[2000];
  char* full_path7 = new char[2000];
  char* full_path8 = new char[2000];
  char* full_path9 = new char[2000];
  char* full_path10 = new char[2000];
  char* full_path11= new char[2000];
  char *leg_head = new char[200];
  int n=0;
  char *dataset=new char[200];
  char *year =new char[200];
  //  float energyy[2]={};
  int n_files=42;
  char *string_png = new char[200];
  vector<string>baseline1, baseline;
  vector<string> legend_texts, legend_texts_v1;
  
 int which_Lept=1;
  int which_TFBins=1;
  vector<string>  Nlsp_m;
  TString Gluino_m = gluino_m.c_str();
  TString Model = model.c_str();
  TString varScanto = variableScan.c_str();
  vector <int> scan_values;
  vector <int> scan_values1;
  // if(varScanto.Contains("baseline_leppt"))
  //   {
  //     scan_values = {30,40,50,60,70,100};
  //   }
  // else if (varScanto.Contains("baseline_subleadleppt"))
  //   {
  //     scan_values = {60,100};
  //     scan_values1 = {40,53,60};
  //   }
  // else if (varScanto.Contains("baseline1_mll_gt"))
  //   scan_values = {0,150,200,250,300,350,400,500,600,700,800};
  // else if (varScanto.Contains("baseline2_jetpt"))
  //   scan_values = {175,185,195,200,210,230,250,300};
  // else if (varScanto.Contains("baseline2_ak4JetPt"))
  //   scan_values = {20,30,40,50,60,80,100};
  // else if (varScanto.Contains("mlj"))
  //   scan_values = {200,400,600,800,1000,1200,1400};

  std::vector<int> leadlep_pts     = {30,40,50,60,70,80,100,150,200};
  std::vector<int> subleadlep_pts  = {30,40,53,60,70,80,100,150,200};
  std::vector<int> ak8jet_pts      = {175,185,195,200,210,230,250,300};
  std::vector<int> ak4jet_pts      = {30,40,50,60,80,100,150,200};
  std::vector<int> ak8lsf_cuts ={1,2,3,4,5,6,75,85,9};
  std::vector<int> ak8msd_cuts ={20,30,40,50,60,70,100,150};
  std::vector<int> mll_cuts = {150,200,250,300,350,400,500,600,700,800};
  std::vector<int> minv_w_cuts = {200,400,600,800,1000,1200,1400};

//   ScanConfig scan_pt_boosted {
//   ScanType::LepPt_SublepPt_JetPt,
//   "Significance scan",
//   &leadlep_pts,
//   &subleadlep_pts,
//   &ak8jet_pts,
//   "Lead lepton p_{T} [GeV]",
//   "Sublead lepton p_{T} [GeV]",
//   "AK8 jet p_{T} [GeV]"
// };

// ScanConfig scan_pt_resolved {
//   ScanType::LepPt_SublepPt_JetPt,
//   "Significance scan",
//   &leadlep_pts,
//   &subleadlep_pts,
//   &ak4jet_pts,
//   "Lead lepton p_{T} [GeV]",
//   "Sublead lepton p_{T} [GeV]",
//   "AK4 jet p_{T} [GeV]"
// };

// ScanConfig scan_mll_minv {
//   ScanType::Mll_Minv,
//   "Significance scan",
//   &mll_cuts,
//   &minv_w_cuts,
//   nullptr,
//   "m_{ll} [GeV]",
//   "m_{lj} [GeV]",
//   ""
// };

  // struct Region {
  //   std::string name;
  //   int leadlep_pt;
  //   int subleadlep_pt;
  //   int ak8jet_pt;
  // };
  // std::vector<Region> regions;
  // std::vector<Region> regions_resolved;
  RegionMode mode;
  
  if (varScanto.Contains("resolved_mllvsminv"))
    mode = RegionMode::Resolved_MllVsMinv;
  else if (varScanto.Contains("resolved_mll"))
    mode = RegionMode::Resolved_Mll;
  else if (varScanto.Contains("resolved_minv"))
    mode = RegionMode::Resolved_Minv;
  else if (varScanto.Contains("resolved"))
    mode = RegionMode::Resolved_Pt;
  else   if (varScanto.Contains("boosted_mllvsminv"))
    mode = RegionMode::Boosted_MllVsMinv;
  else if (varScanto.Contains("boosted_mll"))
    mode = RegionMode::Boosted_Mll;
  else if (varScanto.Contains("boosted_minv"))
    mode = RegionMode::Boosted_Minv;
  else if (varScanto.Contains("boosted_ak8"))
    {
    mode = RegionMode::Boosted_AK8;
    }

  // else if (varScanto.Contains("boosted"))
  //   mode = RegionMode::Boosted_Pt;
  // else if (varScanto.Contains("boosted_ak8"))
  //   {
  //     cout<<" choosing correct mode for regions"<<endl;
  //   mode = RegionMode::Boosted_AK8;
  //   }
  else
    mode = RegionMode::Boosted_Pt;

  auto regions = buildRegions(mode,
			      leadlep_pts,
			      subleadlep_pts,
			      ak4jet_pts,
			      ak8jet_pts,
			      mll_cuts,
			      minv_w_cuts,
			      ak8lsf_cuts,
			      ak8msd_cuts);


ScanConfig scan_boosted_pt {
  ScanType::LepPt_SublepPt_JetPt,
  "Significance scan",
  &leadlep_pts,
  &subleadlep_pts,
  &ak8jet_pts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "AK8 jet p_{T} [GeV]"
};

ScanConfig scan_resolved_pt {
  ScanType::LepPt_SublepPt_JetPt,
  "Significance scan",
  &leadlep_pts,
  &subleadlep_pts,
  &ak4jet_pts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "AK4 jet p_{T} [GeV]"
};

ScanConfig scan_resolved_mll {
  ScanType::Mll_resolved,
  "Significance scan",
  &leadlep_pts,
  &subleadlep_pts,
  &mll_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{ll} [GeV]",
};
ScanConfig scan_boosted_mll {
  ScanType::Mll_boosted,
  "Significance scan",
   &leadlep_pts,
  &subleadlep_pts,
  &mll_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{ll} [GeV]",
};

ScanConfig scan_resolved_minv {
  ScanType::Minv_resolved,
  "Significance scan",
   &leadlep_pts,
  &subleadlep_pts,
  &minv_w_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{lljj} [GeV]",
};
ScanConfig scan_boosted_minv {
  ScanType::Minv_boosted,
  "Significance scan",
   &leadlep_pts,
  &subleadlep_pts,
  &minv_w_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{lJ} [GeV]",
};

ScanConfig scan_boosted_ak8 {
  ScanType::AK8,
  "Significance scan",
  &ak8jet_pts,
  &ak8lsf_cuts,
  &ak8msd_cuts,
  "AK8 p_{T} [GeV]",
  "AK8 LSF",
  "AK8 msd [GeV]",
};


ScanConfig scan_resolved_mll_minv {
  ScanType::Mll_Minv_resolved,
  "Significance scan",
  &mll_cuts,
  &minv_w_cuts,
  nullptr,
  "m_{ll} [GeV]",
  "m_{lljj} [GeV]",
  ""
};
 ScanConfig scan_boosted_mll_minv {
  ScanType::Mll_Minv_boosted,
  "Significance scan",
  &mll_cuts,
  &minv_w_cuts,
  nullptr,
  "m_{ll} [GeV]",
  "m_{lJ} [GeV]",
  ""
};


// ================================
// 4. Choose scan based on region mode
// ================================

ScanConfig* scanCfg = nullptr;

 if (mode == RegionMode::Boosted_Pt)
   scanCfg = &scan_boosted_pt;
 else if (mode == RegionMode::Resolved_Pt)
   scanCfg = &scan_resolved_pt;
 else if (mode == RegionMode::Resolved_MllVsMinv)
   scanCfg = &scan_resolved_mll_minv;
 else if (mode == RegionMode::Boosted_MllVsMinv)
   scanCfg = &scan_boosted_mll_minv;
 else if (mode == RegionMode::Resolved_Mll)
    scanCfg = &scan_resolved_mll;
 else if (mode == RegionMode::Boosted_Mll)
   scanCfg = &scan_boosted_mll;
 else if (mode == RegionMode::Boosted_AK8)
   scanCfg = &scan_boosted_ak8;
 else if (mode == RegionMode::Resolved_Minv)
    scanCfg = &scan_resolved_minv;
 else if (mode == RegionMode::Boosted_Minv)
   scanCfg = &scan_boosted_minv;
 // if(varScanto.Contains("boosted")){
  //   cout<< "Hey!!! I am in boosted loop - filling regions correctly -- check your third argument if it is boosted."<<endl;
  //   for (int lep : leadlep_pts) {
  // 	for (int sublep : subleadlep_pts) {
	  
  // 	  if (sublep > lep) continue;
	  
  // 	  for (int ak8 : ak8jet_pts) {
	    
  // 	    std::string region_name =
  // 	      "wr_mumu_boosted_sr_baseline_leppt" + std::to_string(lep) +
  // 	      "_subleppt" + std::to_string(sublep) +
  // 	      "_ak8jet"   + std::to_string(ak8);
	    
  // 	    Region r;
  // 	    r.name = region_name;
  // 	    r.leadlep_pt = lep;
  // 	    r.subleadlep_pt = sublep;
  // 	    r.ak8jet_pt = ak8;
	    
  // 	    regions.push_back(r);
  // 	  }
  // 	}
  //     }
  //   }
  //   else {
  
  //     for (int lep : leadlep_pts) {
  // 	for (int sublep : subleadlep_pts) {
	  
  // 	  if (sublep > lep) continue;
	  
  // 	  for (int ak4 : ak4jet_pts) {
	    
  // 	    std::string region_name =
  // 	      "wr_mumu_boosted_sr_baseline_leppt" + std::to_string(lep) +
  // 	      "_subleppt" + std::to_string(sublep) +
  // 	      "_ak4jet"   + std::to_string(ak4);
	    
  // 	    Region r;
  // 	    r.name = region_name;
  // 	    r.leadlep_pt = lep;
  // 	    r.subleadlep_pt = sublep;
  // 	    r.ak8jet_pt = ak4;
	    
  // 	    regions.push_back(r);
  // 	  }
  // 	}
  //     }
  //   }
    
  
// TH3D* h3_sig = new TH3D(
//   "h3_sig",
//   "Significance scan;"
//   "Lead lepton p_{T} [GeV];"
//   "Sublead lepton p_{T} [GeV];"
//   "AK8 jet p_{T} [GeV]",
//   leadlep_pts.size(),    leadlep_pts.front()-0.5,    leadlep_pts.back()+0.5,
//   subleadlep_pts.size(), subleadlep_pts.front()-0.5, subleadlep_pts.back()+0.5,
//   ak4jet_pts.size(),     ak4jet_pts.front()-0.5,     ak4jet_pts.back()+0.5
// );

// for (size_t i = 0; i < leadlep_pts.size(); ++i)
//   h3_sig->GetXaxis()->SetBinLabel(i+1, std::to_string(leadlep_pts[i]).c_str());

// for (size_t i = 0; i < subleadlep_pts.size(); ++i)
//   h3_sig->GetYaxis()->SetBinLabel(i+1, std::to_string(subleadlep_pts[i]).c_str());

// for (size_t i = 0; i < ak4jet_pts.size(); ++i)
//   h3_sig->GetZaxis()->SetBinLabel(i+1, std::to_string(ak4jet_pts[i]).c_str());

  vector<string> regions_baseline={"wr_ee_boosted_sr","wr_ee_resolved_sr"};
  vector<string> varName ={"mass_fourobject","mass_twoobject"};
  vector <string> xlabel = {"M_{lljj}","M_{lJ}"};
  legend_texts ={"ee Boosted SR","ee Resolved SR"};
  vector <string>legend_title;
  vector<string> filetag= {"2018","2017","2016postVFP","2016preVFP","2016","FullRun2"};
  vector<float> energyy={ 59.74,41.53,16.5,19.5,36,137.19};
  vector <int> rebin {1};//1,1,4,4,4,10,4,4,4,4,4,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
  vector<double> ymin ={0.1, 0.1,0.1, 0.1,0.1, 0.1,0.1, 0.1,0.1, 0.1,0.1,0.1,0.1, 0.1,0.1, 0.1,0.1, 0.1,0.1, 0.1,0.1, 0.1,0.1,0.1,0.1,0.1};
  vector<double> ymax={1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000};
  vector<double> xmin ={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
  vector<double> xmax={8000,1000,1000,1000,2500,2000,3000,5000,1000,5000,6000,55,15,20,40,35,130,150,15,80,80,110,110};

  bool flag=false;
  n_files=7;
  double total_sigEvents[n_files];
  MassInfo m[7];
  MassInfo m_resolved[7];
  f1[0] = new TFile("WRAnalyzer_allbkg.root");
      std::vector<TH3D*> h3_histograms;
std::vector<TH2D*> h2_histograms;

  if(Model.Contains("WR") && Gluino_m.Contains("2000")){
      Nlsp_m = {"100","500","900","1700"};
      legend_title={"M_{W} = 2000",};      
      legend_texts_v1 = {"M_{N} = 100 GeV","M_{N} = 500 GeV","M_{N} = 900 GeV","M_{N} = 1700 GeV"};
      //      cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR2000_N100.root");
      f[1] = new TFile("WRAnalyzer_signal_WR2000_N500.root");
      f[2] = new TFile("WRAnalyzer_signal_WR2000_N900.root");
      f[3] = new TFile("WRAnalyzer_signal_WR2000_N1700.root");
      n_files=4;
      // f1[3] = new TFile("WRAnalyzer_TT_TW.root");
      // f1[2] = new TFile("WRAnalyzer_DYJets.root");
      // f1[1] = new TFile("WRAnalyzer_Nonprompt.root");
      f1[0] = new TFile("WRAnalyzer_allbkg.root");
      double xs100 = GetXsec(2000, 100);
      double xs500 = GetXsec(2000, 500);
      double xs900 = GetXsec(2000, 900);
      double xs1700 = GetXsec(2000, 1700);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;
      m[0] = reader.get(2000, 100);
      m[1] = reader.get(2000, 500);
      m[2] = reader.get(2000, 900);
      m[3] = reader.get(2000, 1700);
      m_resolved[0] = reader_resolved.get(2000, 100);
      m_resolved[1] = reader_resolved.get(2000, 500);
      m_resolved[2] = reader_resolved.get(2000, 900);
      m_resolved[3] = reader_resolved.get(2000, 1700);

      // std::cout << "Cross sections: "
      // 		<< xs100 << " " <<  total_sigEvents[0] <<" "
      // 		<< xs500 << " " <<  total_sigEvents[1] <<" "
      // 		<< xs900 << " " <<  total_sigEvents[2] <<" "
      // 		<< xs1700 << total_sigEvents[3] <<" " <<std::endl;


      // defining 3D histograms
      std::vector<std::string> Nlsp_m = {"100","500","900","1700"};
    std::vector<std::string> WR_m   = {"2000"}; // assuming only one WR mass for now
for (size_t i = 0; i < Nlsp_m.size(); ++i) {

  if ((scanCfg->type == ScanType::Mll_Minv_resolved) ||(scanCfg->type == ScanType::Mll_Minv_boosted) ) {

    TH2D* h2 = new TH2D(
      Form("h2_sig_%zu", i),
      scanCfg->title.c_str(),
      scanCfg->xvals->size(), 0.5, scanCfg->xvals->size() + 0.5,
      scanCfg->yvals->size(), 0.5, scanCfg->yvals->size() + 0.5
    );

    for (size_t ix = 0; ix < scanCfg->xvals->size(); ++ix)
      h2->GetXaxis()->SetBinLabel(ix + 1, std::to_string(scanCfg->xvals->at(ix)).c_str());

    for (size_t iy = 0; iy < scanCfg->yvals->size(); ++iy)
      h2->GetYaxis()->SetBinLabel(iy + 1, std::to_string(scanCfg->yvals->at(iy)).c_str());

    h2_histograms.push_back(h2);
  }

  else {

    TH3D* h3 = new TH3D(
      Form("h3_sig_%zu", i),
      scanCfg->title.c_str(),
      scanCfg->xvals->size(), 0.5, scanCfg->xvals->size() + 0.5,
      scanCfg->yvals->size(), 0.5, scanCfg->yvals->size() + 0.5,
      scanCfg->zvals->size(), 0.5, scanCfg->zvals->size() + 0.5
    );

    for (size_t ix = 0; ix < scanCfg->xvals->size(); ++ix)
      h3->GetXaxis()->SetBinLabel(ix + 1, std::to_string(scanCfg->xvals->at(ix)).c_str());

    for (size_t iy = 0; iy < scanCfg->yvals->size(); ++iy)
      h3->GetYaxis()->SetBinLabel(iy + 1, std::to_string(scanCfg->yvals->at(iy)).c_str());

    for (size_t iz = 0; iz < scanCfg->zvals->size(); ++iz)
      h3->GetZaxis()->SetBinLabel(iz + 1, std::to_string(scanCfg->zvals->at(iz)).c_str());

    h3_histograms.push_back(h3);
  }
}

  //       std::string hname = "h3_sig_WR" + WR_m[0] + "_N" + Nlsp_m[i];
  //       std::string htitle = "Significance scan;"
  //                            "Lead lepton p_{T} [GeV];"
  //                            "Sublead lepton p_{T} [GeV];"
  //                            "AK8 jet p_{T} [GeV]";
	
  //       // Create histogram
  //       TH3D* h3 = new TH3D(
  //           hname.c_str(),
  //           htitle.c_str(),
  //           leadlep_pts.size(),    leadlep_pts.front()-0.5,    leadlep_pts.back()+0.5,
  //           subleadlep_pts.size(), subleadlep_pts.front()-0.5, subleadlep_pts.back()+0.5,
  //           ak4jet_pts.size(),     ak4jet_pts.front()-0.5,     ak4jet_pts.back()+0.5
  //       );

  //       // Set X axis labels
  //       for (size_t ix = 0; ix < leadlep_pts.size(); ++ix)
  //           h3->GetXaxis()->SetBinLabel(ix+1, std::to_string(leadlep_pts[ix]).c_str());

  //       // Set Y axis labels
  //       for (size_t iy = 0; iy < subleadlep_pts.size(); ++iy)
  //           h3->GetYaxis()->SetBinLabel(iy+1, std::to_string(subleadlep_pts[iy]).c_str());

  //       // Set Z axis labels
  //       for (size_t iz = 0; iz < ak4jet_pts.size(); ++iz)
  //           h3->GetZaxis()->SetBinLabel(iz+1, std::to_string(ak4jet_pts[iz]).c_str());

  //       // Store histogram
  //       h3_histograms.push_back(h3);

  //       std::cout << "Created histogram: " << hname << std::endl;
  //   }

  // }
    }

    if(Model.Contains("WR") && Gluino_m.Contains("4000")){
      Nlsp_m = {"100","1300","2900","3500"};//"50","100","200","400","600","1000"};                                                                                            
      legend_title={"M_{W} = 4000",};
      legend_texts_v1 = {"M_{N} = 100 GeV","M_{N} = 1300 GeV","M_{N} = 2900 GeV","M_{N} = 3500 GeV"};
      //cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR4000_N100.root");
      f[1] = new TFile("WRAnalyzer_signal_WR4000_N1300.root");
      f[2] = new TFile("WRAnalyzer_signal_WR4000_N2900.root");
      f[3] = new TFile("WRAnalyzer_signal_WR4000_N3500.root");
      n_files=4;
      double xs100 = GetXsec(4000, 100);
      double xs500 = GetXsec(4000, 1300);
      double xs900 = GetXsec(4000, 2900);
      double xs1700 = GetXsec(4000, 3500);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;

    }

     if(Model.Contains("WR") && Gluino_m.Contains("6000")){
      Nlsp_m = {"100","2100","3500","5700"};//"50","100","200","400","600","1000"};
      legend_title={"M_{W} = 6000",};
      legend_texts_v1 = {"M_{N} = 100 GeV","M_{N} = 2100 GeV","M_{N} = 3500 GeV","M_{N} = 5700 GeV"};
      //cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR6000_N100.root");
      f[1] = new TFile("WRAnalyzer_signal_WR6000_N2100.root");
      f[2] = new TFile("WRAnalyzer_signal_WR6000_N3500.root");
      f[3] = new TFile("WRAnalyzer_signal_WR6000_N5700.root");
      n_files=4;
      double xs100 = GetXsec(6000, 100);
      double xs500 = GetXsec(6000, 2100);
      double xs900 = GetXsec(6000, 3500);
      double xs1700 = GetXsec(6000, 5700);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;

    }

     if(Model.Contains("WR") && Gluino_m.Contains("8000")){
      Nlsp_m = {"100","2500","4500","7500"};//"50","100","200","400","600","1000"};                                                                                          
      legend_title={"M_{W} = 8000",};
      legend_texts_v1 = {"M_{N} = 100 GeV","M_{N} = 2500 GeV","M_{N} = 4500 GeV","M_{N} = 7500 GeV"};
      //cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR8000_N100.root");
      f[1] = new TFile("WRAnalyzer_signal_WR8000_N2500.root");
      f[2] = new TFile("WRAnalyzer_signal_WR8000_N4500.root");
      f[3] = new TFile("WRAnalyzer_signal_WR8000_N7500.root");
      n_files=4;
      f1[3] = new TFile("WRAnalyzer_TT_TW.root");
      f1[2] = new TFile("WRAnalyzer_DYJets.root");
      f1[1] = new TFile("WRAnalyzer_Nonprompt.root");
      f1[0] = new TFile("WRAnalyzer_Other.root");
      double xs100 = GetXsec(8000, 100);
      double xs500 = GetXsec(8000, 2500);
      double xs900 = GetXsec(8000, 4500);
      double xs1700 = GetXsec(8000, 7500);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;

    }

     if(Model.Contains("NR") && Gluino_m.Contains("100")){
       Nlsp_m = {"2000","4000","6000","8000"};//"50","100","200","400","600","1000"};
       legend_title={"M_{N} = 100",};
      legend_texts_v1 = {"M_{W} = 2000 GeV","M_{W} = 4000 GeV","M_{W} = 6000 GeV","M_{W} = 8000 GeV"};
      //cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR2000_N100.root");
      f[1] = new TFile("WRAnalyzer_signal_WR4000_N100.root");
      f[2] = new TFile("WRAnalyzer_signal_WR6000_N100.root");
      f[3] = new TFile("WRAnalyzer_signal_WR8000_N100.root");
      n_files=4;
      f1[3] = new TFile("WRAnalyzer_TT_TW.root");
      f1[2] = new TFile("WRAnalyzer_DYJets.root");
      f1[1] = new TFile("WRAnalyzer_Nonprompt.root");
      f1[0] = new TFile("WRAnalyzer_Other.root");
      double xs100 = GetXsec(2000, 100);
      double xs500 = GetXsec(4000, 100);
      double xs900 = GetXsec(6000, 100);
      double xs1700 = GetXsec(8000, 100);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;

    }

     if(Model.Contains("NR") && Gluino_m.Contains("700")){
       Nlsp_m = {"2000","4000","6000","8000"};//"50","700","200","400","600","7000"};                                                                                       
       legend_title={"M_{N} = 700",};
      legend_texts_v1 = {"M_{W} = 2000 GeV","M_{W} = 4000 GeV","M_{W} = 6000 GeV","M_{W} = 8000 GeV"};
      //cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR2000_N700.root");
      f[1] = new TFile("WRAnalyzer_signal_WR4000_N700.root");
      f[2] = new TFile("WRAnalyzer_signal_WR6000_N700.root");
      f[3] = new TFile("WRAnalyzer_signal_WR8000_N700.root");
      n_files=4;
      f1[3] = new TFile("WRAnalyzer_TT_TW.root");
      f1[2] = new TFile("WRAnalyzer_DYJets.root");
      f1[1] = new TFile("WRAnalyzer_Nonprompt.root");
      f1[0] = new TFile("WRAnalyzer_Other.root");
      double xs100 = GetXsec(2000, 700);
      double xs500 = GetXsec(4000, 700);
      double xs900 = GetXsec(6000, 700);
      double xs1700 = GetXsec(8000, 700);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;

    }

      if(Model.Contains("NR") && Gluino_m.Contains("1100")){
       Nlsp_m = {"2000","4000","6000","8000"};//"50","1100","200","400","600","11000"};                                                                                        
       legend_title={"M_{N} = 1100",};
      legend_texts_v1 = {"M_{W} = 2000 GeV","M_{W} = 4000 GeV","M_{W} = 6000 GeV","M_{W} = 8000 GeV"};
      //cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR2000_N1100.root");
      f[1] = new TFile("WRAnalyzer_signal_WR4000_N1100.root");
      f[2] = new TFile("WRAnalyzer_signal_WR6000_N1100.root");
      f[3] = new TFile("WRAnalyzer_signal_WR8000_N1100.root");
      n_files=4;
      f1[3] = new TFile("WRAnalyzer_TT_TW.root");
      f1[2] = new TFile("WRAnalyzer_DYJets.root");
      f1[1] = new TFile("WRAnalyzer_Nonprompt.root");
      f1[0] = new TFile("WRAnalyzer_Other.root");
      double xs100 = GetXsec(2000, 1100);
      double xs500 = GetXsec(4000, 1100);
      double xs900 = GetXsec(6000, 1100);
      double xs1700 = GetXsec(8000, 1100);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;

    }

       if(Model.Contains("NR") && Gluino_m.Contains("1900")){
       Nlsp_m = {"2000","4000","6000","8000"};//"50","1100","200","400","600","11000"};                                                                                    
       legend_title={"M_{N} = 1900",};
      legend_texts_v1 = {"M_{W} = 2000 GeV","M_{W} = 4000 GeV","M_{W} = 6000 GeV","M_{W} = 8000 GeV"};
      //cout<<"in correct loop"<<endl;
      f[0] = new TFile("WRAnalyzer_signal_WR2000_N1900.root");
      f[1] = new TFile("WRAnalyzer_signal_WR4000_N1900.root");
      f[2] = new TFile("WRAnalyzer_signal_WR6000_N1900.root");
      f[3] = new TFile("WRAnalyzer_signal_WR8000_N1900.root");
      n_files=4;
      f1[3] = new TFile("WRAnalyzer_TT_TW.root");
      f1[2] = new TFile("WRAnalyzer_DYJets.root");
      f1[1] = new TFile("WRAnalyzer_Nonprompt.root");
      f1[0] = new TFile("WRAnalyzer_Other.root");
      double xs100 = GetXsec(2000, 1900);
      double xs500 = GetXsec(4000, 1900);
      double xs900 = GetXsec(6000, 1900);
      double xs1700 = GetXsec(8000, 1900);
      total_sigEvents[0] = xs100 *59.58*1000;
      total_sigEvents[1] = xs500 *59.58*1000;
      total_sigEvents[2] = xs900 * 59.58*1000;
      total_sigEvents[3] = xs1700 * 59.58*1000;

    }


    int  i = 1; 
    int  n_var = varName.size();
    int n_cut = baseline.size();
    int n_final = i+n_files;
    int n_start=0;
    TGraphErrors* gr_significance[10];
    for (int i = 0; i < 10; i++)
      gr_significance[i] = new TGraphErrors(); 
    std::string region;
    //    for(int ir =0; ir<regions_baseline.size(); ir++){
    int i_r=0;
    vector<TGraph*> hist_list_Bjets;
    for (const auto& r : regions) {
      //  vector<TGraph*> hist_list_Bjets;
      //      for(int i_cut=0; i_cut<scan_values.size();i_cut++){
	// if(i_cut==0)
	//   region = regions_baseline[ir]+regions_str;
	// else if ((regions_baseline[ir].find("sublead") != string::npos))//wr_ee_boosted_sr_baseline_subleadleppt40_lead60
	//   region = regions_baseline[ir]+variableScan+std::to_string(scan_values1[i_cut])+"_lead"+scan_values[i_cut];
	// else
	//   region = regions_baseline[ir]+variableScan+std::to_string(scan_values[i_cut]);
      i_r++;
      //if(i_r>3) continue;
	for(int i_var=0; i_var<2;i_var++)
	  {
	    vector<TH1D*> hist_list_Njets;
	  
	    if ((regions_str.find("boosted") != string::npos)&& (r.name.find("ak4")) &&  (((varName[i_var].find("four")!=string::npos)) ||((varName[i_var].find("ak4")!=string::npos)) || ((variableScan.find("baseline3_mlj")!=string::npos))|| ((variableScan.find("baseline3")!=string::npos))))
	    {
	      //cout<<"skipping "<<varName[i_var].c_str()<<"\t"<<r.name.c_str()<<endl;	   
	      continue;
	    }
	  if((regions_str.find("resolved") != string::npos) && ((varName[i_var].find("AK8")!=string::npos)||(varName[i_var].find("twoobject")!=string::npos) || (varName[i_var].find("lsf")!=string::npos)))
	    continue;
	  //cout<<"keeping"<<"\t"<<varName[i_var].c_str()<<"\t"<<r.name.c_str()<<endl;
	   for(int i_file=0; i_file<n_final;i_file++)
	     {
	       sprintf(hist_name,"%s_%s",varName[i_var].c_str(),r.name.c_str());

	       //cout<< "updated "<<hist_name<<"\t"<<r.name.c_str()<<endl;
	       TDirectory *Td_hist = (TDirectory*)f1[0]->Get(region.c_str());
	       TH1D* h_resp;// = (TH1D*)Td_hist->Get(hist_name);
	       if(i_file<1){
		 //cout<<hist_name<<"\t"<<f1[i_file]->GetName()<<"\t"<<rebin[i_var]<<"\t"<<xmin[i_var]<<"\t"<<xmax[i_var]<<"\t"<<i_var<<endl;
		 Td_hist = (TDirectory*)f1[i_file]->Get(r.name.c_str());
		 h_resp = (TH1D*)Td_hist->Get(hist_name);
		 //cout<<"signal samples"<<"\t"<<h_resp<<"\t"<<i_file<<endl;
	       }
	       else
		 {
		   //cout<<"onsdie  "<<hist_name<<"\t"<<f[i_file-1]->GetName()<<"\t"<<i_var<<"\t"<<i_file<<"\t"<<r.name.c_str()<<"\t"<<f[i_file-1]->GetName()<<"\t"<<endl;
		   Td_hist = (TDirectory*)f[i_file-1]->Get(r.name.c_str());
		   h_resp = (TH1D*)Td_hist->Get(hist_name);
		 }
	       ////cout<<"resp "<<h_resp->Integral()<<"\t"<<rebin[i_var]<<"\t"<<xmin[i_var]<<"\t"<<xmax[i_var]<<endl;
	       //	       h_resp= setMyRange(h_resp,xmin[i_var],xmax[i_var]+0.01*xmax[i_var]);
	       setLastBinAsOverFlow(h_resp);
	       h_resp->Rebin(1);
	       // if(rebin[i_var]!=1){
               //   h_resp->Rebin(rebin[i_var]);
               // }
	       //h_resp= setMyRange(h_resp,xmin[i_var],xmax[i_var]+0.01*xmax[i_var]);
	       h_resp->Scale(59.74*1000);
	       hist_list_Njets.push_back(h_resp); 
	       double factor=1.0;
	       // h_resp->Scale(factor/h_resp->Integral());
	       // h_resp2->Scale(factor/h_resp2->Integral());
	       //cout<<"resp " <<"\t"<<h_resp->Integral()<<"\t"<<hist_name<<"\t"<<hist_list_Njets.size()<<endl;
	     }	  
	   TH1D* h_BGSum ;
	   h_BGSum =(TH1D*)hist_list_Njets.at(0)->Clone();
	   //hist_list_Njets.push_back(h_BGSum);
	   
	   for (int n = 1; n < hist_list_Njets.size(); n++) {	     
	     TH1D* h_signal_replica = (TH1D*)hist_list_Njets.at(n)->Clone(); 
	     TH1D* hS = hist_list_Njets.at(n);
	     if(!(regions_str.find("boosted") != string::npos))
	       m[n-1] = m_resolved[n-1];
	     double Signif, Signif_err;
	     Signif, Signif_err= computeSignificance( hS, h_BGSum,m[n-1].mean, m[n-1].sigma, m[n-1].integral, methodSignif,sigmaRange);	     
	     int luv = 10000 * r.leadlep_pt + 1000 * r.subleadlep_pt + r.ak8jet_pt;
	     cout<<"yes "<<Signif<<"\t"<<n<<"\t"<<r.leadlep_pt<<"\t"<<r.subleadlep_pt<<"\t"<<r.ak8jet_pt<<"\t"<<"\t"<<hS->Integral()<<"\t"<<h_BGSum->Integral()<<"\t"<<m[n-1].mean<<"\t"<<m[n-1].sigma<<"\t"<<m[n-1].integral<<endl;

	     gr_significance[n-1]->SetPoint(i_r,  i_r, Signif);
	     
	     int xbin = -1, ybin = -1, zbin = -1;
	     //cout<<"\t"<<"scan type"<<endl;
	     if (scanCfg->type == ScanType::LepPt_SublepPt_JetPt) {

	       xbin = findBin(*scanCfg->xvals, r.leadlep_pt);
	       ybin = findBin(*scanCfg->yvals, r.subleadlep_pt);

	       int jetpt = (scanCfg == &scan_resolved_pt) ? r.ak4jet_pt : r.ak8jet_pt;
	       zbin = findBin(*scanCfg->zvals, jetpt);
	       csvFile << r.name << ","
		       << r.leadlep_pt << ","
		       << r.subleadlep_pt << ","
		       << jetpt << ","   
		       << std::fixed << std::setprecision(4) << Signif
		       << "\n";
	       if (xbin > 0 && ybin > 0 && zbin > 0) {
		 h3_histograms.at(n - 1)->SetBinContent(xbin, ybin, zbin, Signif);
		 h3_histograms.at(n - 1)->SetContour(50);
	       }
	     }
	     else if ((scanCfg->type == ScanType::Mll_resolved)||(scanCfg->type == ScanType::Mll_boosted)) {
	       xbin = findBin(*scanCfg->xvals, r.leadlep_pt);
	       ybin = findBin(*scanCfg->yvals, r.subleadlep_pt);
	       int jetpt = (scanCfg == &scan_resolved_pt) ? r.ak4jet_pt : r.ak8jet_pt;
	       zbin = findBin(*scanCfg->zvals, r.mll);
	       csvFile << r.name << ","
                       << r.leadlep_pt << ","
                       << r.subleadlep_pt << ","
                       << r.mll << ","
                       << std::fixed << std::setprecision(4) << Signif
		       << "\n";
	       if (xbin > 0 && ybin > 0 && zbin > 0) {
		 h3_histograms.at(n - 1)->SetBinContent(xbin, ybin, zbin, Signif);
		 h3_histograms.at(n - 1)->SetContour(50);
	       }
	     }
	     else if ((scanCfg->type == ScanType::Minv_resolved)||(scanCfg->type == ScanType::Minv_boosted)) {
		 xbin = findBin(*scanCfg->xvals, r.leadlep_pt);
		 ybin = findBin(*scanCfg->yvals, r.subleadlep_pt);
		 int jetpt = (scanCfg == &scan_resolved_pt) ? r.ak4jet_pt : r.ak8jet_pt;
		 zbin = findBin(*scanCfg->zvals, r.minv);
		csvFile << r.name << ","
                       << r.leadlep_pt << ","
                       << r.subleadlep_pt << ","
                       << r.minv << ","
                       << std::fixed << std::setprecision(4) << Signif
		       << "\n";

		 if (xbin > 0 && ybin > 0 && zbin > 0) {
		   h3_histograms.at(n - 1)->SetBinContent(xbin, ybin, zbin, Signif);
		   h3_histograms.at(n - 1)->SetContour(50);
		 }
	     }
	     else if (scanCfg->type == ScanType::AK8) {
	       xbin = findBin(*scanCfg->xvals, r.ak8jet_pt);
	       ybin = findBin(*scanCfg->yvals, r.ak8_lsf);
	       zbin = findBin(*scanCfg->zvals, r.ak8_msd);
	       csvFile << r.name << ","
                       << r.ak8jet_pt << ","
                       << r.ak8_lsf << ","
                       << r.ak8_msd << ","
                       << std::fixed << std::setprecision(4) << Signif
		       << "\n";

	       if (xbin > 0 && ybin > 0 && zbin > 0) {
		 h3_histograms.at(n - 1)->SetBinContent(xbin, ybin, zbin, Signif);
		 h3_histograms.at(n - 1)->SetContour(50);
	       }
             }

	     else if ((scanCfg->type == ScanType::Mll_Minv_resolved) ||(scanCfg->type == ScanType::Mll_Minv_boosted)) {
	       //cout<<" I am in Mll Minv tool "<<endl;
	       xbin = findBin(*scanCfg->xvals, r.mll);
	       ybin = findBin(*scanCfg->yvals, r.minv);
	       h2_histograms.at(n - 1)->SetBinContent(xbin, ybin, Signif);//}
	     }
	     // //if(n==4){
	     //   int xbin = std::find(leadlep_pts.begin(), leadlep_pts.end(), r.leadlep_pt) - leadlep_pts.begin() + 1;
	     //   int ybin = std::find(subleadlep_pts.begin(), subleadlep_pts.end(), r.subleadlep_pt) - subleadlep_pts.begin() + 1;
	     //   int zbin = std::find(ak8jet_pts.begin(), ak8jet_pts.end(), r.ak8jet_pt) - ak8jet_pts.begin() + 1;
	     //   if(!(regions_str.find("boosted") != string::npos))
	     // 	 zbin = std::find(ak4jet_pts.begin(), ak4jet_pts.end(), r.ak8jet_pt) - ak4jet_pts.begin() + 1;
	     //   cout<<"yes filling 3 D "<<Signif<<"\t"<<xbin<<"\t"<<ybin<<"\t"<<zbin<<endl;
	     //   h3_histograms.at(n-1)->SetBinContent(xbin, ybin, zbin, Signif);
	     //   h3_histograms.at(n-1)->GetZaxis()->SetTitle("Significance");
	     //   h3_histograms.at(n-1)->SetContour(50);
	   }
	  }
    }
	     //      gStyle->SetOptStat(0);
// gStyle->SetPalette(kBird);
//   TCanvas* c1 = new TCanvas("c1", "3D significance scan", 900, 700);
//   h3_sig[n-1]->GetZaxis()->SetTitle("Significance");
// h3_sig->SetContour(50);
//h3_sig->Draw("LEGO2Z");
 
 TFile* neww = new TFile(outfilename.c_str(),"RECREATE");
 neww->cd();
 if(h3_histograms.size()!=0){
 for (int ij=0;ij<4;ij++)
   h3_histograms.at(ij)->Write();
 }
 if(h2_histograms.size()!=0){
   for (int ij=0;ij<4;ij++)
   h2_histograms.at(ij)->Write();
 }
 neww->Close();
 csvFile.close();
 //std::cout << "CSV saved as optimization_scan.csv" << std::endl;
//  h3_sig->Draw("BOX2Z");

  // -----------------------------
  // 5. Save outputs
  // -----------------------------
 // c1->SaveAs("significance_scan_3D.png");

      for (int jj =0;jj<n_files;jj++)
	hist_list_Bjets.push_back(gr_significance[jj]);
    
      //   }
      float energy=energyy[0];
      int xrange=0.0;
      std::string base = "Results";
      
      // fs::path dir = fs::path(base) / region.c_str();
      // if (!fs::exists(dir)) {
      // 	fs::create_directories(dir);}
      
      sprintf(full_path,"%s/significance_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),regions_str.c_str());
    
      // cout<<"varName "<< varName[i_var].c_str() <<"\t"<<i_var<<"\t"<<xlabel[i_var].c_str()<<"\t"<<rebin[i_var]<<"\t"<<ymin[i_var]<<"\t"<<ymax[i_var]<<"\t"<<xmin[i_var]<<"\t"<<xmax[i_var]<<"\t"<<legend_title[0].c_str()<<"\t"<<legend_texts_v1.size()<<endl;

      if(!(regions_str.find("boosted") != string::npos))
	{
	  sprintf(full_path,"%s/significance_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),regions_str.c_str(),pngname.c_str(), methodSignif.c_str());
	  
	}
      else
	{
	  sprintf(full_path,"%s/significance_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[1].c_str(),model.c_str(),gluino_m.c_str(),regions_str.c_str(),pngname.c_str(), methodSignif.c_str());
	
	}
      generate_1Dplot(hist_list_Bjets,hist_list_Bjets,full_path,xTitle.c_str(),"Significance",energy,rebin[0],yminn,ymaxx,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);	
}
      





