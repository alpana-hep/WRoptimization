//root -l 'StackPlots_multifile.C("Results","T5bbbbZgPred","2200")'
#include "Math/MinimizerOptions.h"
#include <filesystem>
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
vector<int> col={kGreen,kBlue,kRed,kCyan,kOrange+1, kViolet, kGray+2, kBlue+2, kMagenta, kBlack};//kGreen+2,kBlue,kViolet,kGray,kViolet+2,kGreen-2,kYellow+1,kGray+2,kMagenta,kBlue+2,kMagenta,kCyan};
vector<int> Style={1001,1001,1001,1001,1001,1001};
//int line_color[11] = {kPink+1, kRed, kBlue,kGray+1 , kGreen+2, kMagenta, kYellow + 2 , kCyan+3,  kBlue + 2 ,kRed+2,kGreen + 3 };
void decorate(TH1D*,int,int );
 
void decorate(TH1D* hist,int i, int j){

    hist->SetLineWidth(3);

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

auto getDynamicMax = [](const std::vector<TGraphErrors*>& graphs, double margin = 1.3) {
    double maxY = -1e99;
    for(auto gr : graphs) {
        if (!gr) continue;
        for(int i = 0; i < gr->GetN(); ++i) {
            double x, y;
            gr->GetPoint(i, x, y);
            double y_up = y + gr->GetErrorY(i); // Incorporate the error bar
            if(y_up > maxY) maxY = y_up;
        }
    }
    // Protect against completely empty graphs
    if (maxY <= -1e98) return 1.0; 
    
    // Scale up to leave room for the legend.
    // (If maxY is negative, scaling by 1.3 might make it smaller, so handle absolute values or zero minimums carefully. 
    // Assuming mostly positive values for yields/significances:)
    return (maxY > 0) ? maxY * margin : maxY * 0.7; 
};
void generate_1Dplot(vector<TGraphErrors*> hist, vector<TGraphErrors*> hist_ratio, char const *tag_name="",char const *xlabel="",char const *ylabel="", float energy=-1, int rebin=-1,double ymin=0,double ymax=0,double xmin=0,double xmax=0, char const *leg_head="",  bool normalize=false, bool log_flag=true, bool DoRebin=false, bool save_canvas=true,  vector<string> legend_texts={"nil"}, char const *legend_title="", TString model=""){  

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
  vector<TGraphErrors*> hist_list_temp;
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
  // if(ymin == 0.0) ymin = 1e-5;
  // if(ymin<0.0) ymin = 1e-4;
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
  mg->GetYaxis()->SetTitle(ylabel);//"#frac{#epsilon}{(2.5+#sqrt{B}+#sigma_{B}}");

  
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

    //  mg->GetXaxis()->SetRangeUser(xmin,xmax);
    mg->SetMinimum(ymin);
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
  mg->GetXaxis()->SetRangeUser(0,80);
  sprintf(canvas_name,"%s_0to80.png",tag_name);    
  canvas_n1->SaveAs(canvas_name);
  sprintf(canvas_name,"%s_0to80.pdf",tag_name);
  canvas_n1->SaveAs(canvas_name);

  mg->GetXaxis()->SetRangeUser(80,150);
  sprintf(canvas_name,"%s_80to150.png",tag_name);
  canvas_n1->SaveAs(canvas_name);
  sprintf(canvas_name,"%s_80to150.pdf",tag_name);
  canvas_n1->SaveAs(canvas_name);

  mg->GetXaxis()->SetRangeUser(150,250);
  sprintf(canvas_name,"%s_150to250.png",tag_name);
  canvas_n1->SaveAs(canvas_name);
  sprintf(canvas_name,"%s_150to250.pdf",tag_name);
  canvas_n1->SaveAs(canvas_name);

  mg->GetXaxis()->SetRangeUser(250,350);
  sprintf(canvas_name,"%s_250to350.png",tag_name);
  canvas_n1->SaveAs(canvas_name);
  sprintf(canvas_name,"%s_250to350.pdf",tag_name);
  canvas_n1->SaveAs(canvas_name);

  

  
}
double Novosibirsk(double *x, double *par) {
    double amp   = par[0];
    double peak  = par[1];
    double width = par[2];
    double tail  = par[3];

    if (width <= 0) return 0.0;

    double arg = 1.0 - ((x[0] - peak) * tail / width);
    if (arg <= 0) return 0.0;

    double k1 = log(arg);
    double k2 = asinh(sqrt(log(4.0)) * tail) / sqrt(log(4.0));
    return amp * exp(-0.5 * (k1*k1/k2/k2 + k2*k2));
}
struct FitResult {
    double chi2;
    int ndf;
    double pval;
    double modelErr;
    double backgroundYield;
    double statErr;
    int flag_goodFit;
    TH1D* fittedHist; 
    std::vector<double> parVals; // New: To store parameter values
    std::vector<double> parErrs; // New: To store parameter errors
};
// struct FitResult {
//     double chi2;
//     int ndf;
//     double pval;
//     double modelErr;
//     double backgroundYield;
//     double statErr;
//   int flag_goodFit;
//     TH1D* fittedHist; 
// };
double expDecreasing(double* x, double* p) {
  return p[0] * std::exp(-p[1] * x[0]+p[2]);
}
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
void saveFitPlot(
    TH1D* h,
    TF1* fit,
     double fitMin,
    double fitMax,
    double binMin, double binMax,
    double x = 0.60,
    double y = 0.85,
    const std::string& tag ="", bool usedDouble =true, const char* tag_name="", double expected=0, double bkg_atpeak=0, double stat_err=0, double model_err=0, const char* title="", string outputFile=""
) {
  TCanvas c("c_fit","",800,600);
  gStyle->SetOptStat(0);
  gPad->SetLogy();
  h->SetTitle(title);
  h->SetLineColor(kBlack);
  h->SetMarkerStyle(20);
  h->Draw("EP");

  fit->SetLineColor(kRed);
  fit->SetLineWidth(2);
  fit->Draw("SAME");

  // Highlight SR
  double xmin = h->GetBinLowEdge(binMin);
  double xmax = h->GetBinLowEdge(binMax+1);
  TBox box(xmin, 0, xmax, h->GetMaximum());
  box.SetFillColorAlpha(kBlue, 0.1);
  box.Draw("SAME");
   TLatex lat;
  lat.SetNDC();
  lat.SetTextSize(0.032);
  lat.SetTextFont(42);

  double a  = fit->GetParameter(0);
  double ea = fit->GetParError(0);
  double b  = fit->GetParameter(1);
  double eb = fit->GetParError(1);
  double C, eC, D, eD;
  // if(usedDouble){
  //   C  = fit->GetParameter(2);
  //   eC = fit->GetParError(2);
  //   D  = fit->GetParameter(3);
  //   eD = fit->GetParError(3);
  // }
  double chi2 = fit->GetChisquare();
  int    ndf  = fit->GetNDF();
  double pval = TMath::Prob(chi2, ndf);
 int nPars = fit->GetNpar();
  double current_y = y - 0.05;
  for (int i = 0; i < nPars; ++i) {
      lat.DrawLatex(x, current_y, Form("p_{%d} = %.3g #pm %.3g", i, fit->GetParameter(i), fit->GetParError(i)));
      current_y -= 0.05;
  }
  lat.DrawLatex(x, y,     Form("Fit range: [%.1f, %.1f]", fitMin, fitMax));
  // lat.DrawLatex(x, y-0.05,Form("A = %.3g #pm %.3g", a, ea));
  // lat.DrawLatex(x, y-0.10,Form("B = %.3g #pm %.3g", b, eb));
  // if(usedDouble){
  // lat.DrawLatex(x, y-0.15,Form("C = %.3g #pm %.3g", C, eC));
  // lat.DrawLatex(x, y-0.20,Form("D = %.3g #pm %.3g", D, eD));
  // }
  lat.DrawLatex(x, y-0.25,Form("#chi^{2}/ndf = %.1f / %d", chi2, ndf));
  lat.DrawLatex(x, y-0.30,Form("p-value = %.3f", pval));
  lat.DrawLatex(x, y-0.35,Form("Events in SB = %.1f",expected ));
  lat.DrawLatex(x, y-0.38,Form("Events in peak = %.1f",bkg_atpeak ));
  lat.DrawLatex(x, y-0.43,Form("Modeling uncertainty = %.1f",model_err ));
  lat.DrawLatex(x, y-0.47,Form("Stat. uncertainty = %.1f",stat_err ));

  c.SaveAs(Form("%s/%s_%s.png", outputFile.c_str(),tag_name, tag.c_str()));
}
bool isAcceptableFit(TFitResultPtr r, TF1* f)
{
  if (r.Get() != nullptr && r->Status() == 0 && r->CovMatrixStatus()==3 ) //(!r->GetCovarianceMatrix().IsValid()) )
    return true;  // stop immediately, no extra physics sanity checks
  else
    return false;
}
TFitResultPtr smartFit(TH1* h, TF1* fit, double& fitMin, double& fitMax, double mean, double sigma,double sigmaRange)
{
    TFitResultPtr r;

    cout<<" \t"<< " --- 0. Nominal fit ---"<<endl;
    r = h->Fit(fit, "RS", "", fitMin, fitMax);
    bool goodFit= false;
    if (r.Get() && r->Status() == 0 && r->GetCovarianceMatrix().IsValid()) goodFit=true;

    if(!goodFit){
    cout<<"\t"<<" --- 1. Stronger minimization ---"<<endl;
    ROOT::Math::MinimizerOptions::SetDefaultStrategy(2);
    r = h->Fit(fit, "RS M", "", fitMin, fitMax);
    fit->SetNpx(1000);
    if (r.Get() && r->Status() == 0 && r->GetCovarianceMatrix().IsValid()) goodFit=true;
    }
    if(!goodFit){
    ROOT::Math::MinimizerOptions::SetDefaultStrategy(1);
    r = h->Fit(fit, "RS M", "", fitMin, fitMax);
    if (r.Get() && r->Status() == 0 && r->GetCovarianceMatrix().IsValid()) goodFit=true;
    ROOT::Math::MinimizerOptions::SetDefaultStrategy(2);
    }
    
    cout<<" --- 2. Rebin + shrink range ---"<<endl;
    h->Rebin(2);  
    int binMin = h->FindBin(mean - (sigmaRange+0.2)*sigma);
    int binMax = h->FindBin(mean + (sigmaRange+0.5)*sigma);
    fitMin = h->GetXaxis()->GetBinLowEdge(binMin);
    fitMax = h->GetXaxis()->GetBinUpEdge(binMax);
    if(!goodFit){
    r = h->Fit(fit, "RS", "", fitMin, fitMax);
    if (r.Get() && r->Status() == 0) goodFit=true;

    }
    if(!goodFit){
    cout<<"--- 3. Reseed from single exponential ---"<<endl;
    TF1 single("single", "[0]*exp(-[1]*x)", fitMin, fitMax);
    h->Fit(&single, "RQS");

    fit->SetParameter(0, single.GetParameter(0));
    fit->SetParameter(2, single.GetParameter(1));
    fit->SetParameter(3, single.GetParameter(1));
    fit->SetParameter(1, 0.5);

    r = h->Fit(fit, "RS ", "", fitMin, fitMax);
    }
    return r;  // return last attempt if nothing succeeded
}

// TFitResultPtr smartFit(
//     TH1* h,
//     TF1* fit,
//     double& fitMin,
//     double& fitMax,
//     double mean, double sigma,double sigmaRange
// )
// {
//   //ROOT::Math::MinimizerOptions::SetDefaultStrategy(2);
//   TFitResultPtr r;
//   // --- 0. Nominal fit ---
//   r = h->Fit(fit, "RS", "", fitMin, fitMax);
//   if (isAcceptableFit(r, fit)) return r;

//   // --- 1. Stronger minimization ---
//   ROOT::Math::MinimizerOptions::SetDefaultStrategy(2);
//   r = h->Fit(fit, "RS M", "", fitMin, fitMax);
//   fit->SetNpx(1000);
//   if (isAcceptableFit(r, fit)) return r;
//   ROOT::Math::MinimizerOptions::SetDefaultStrategy(1);
//   r = h->Fit(fit, "RS M", "", fitMin, fitMax);
//   if (isAcceptableFit(r, fit)) return r;

//   // --- 2. Physics-motivated parameter limits ---
//   // fit->SetParLimits(0, 0.0, 1e6);
//   // fit->SetParLimits(1, 0.0, 1.0);
//   // fit->SetParLimits(2, 1e-4, 0.1);
//   // fit->SetParLimits(3, 1e-4, 0.1);
//   //  h->Rebin(2);
  
//   r = h->Fit(fit, "RS M", "", fitMin, fitMax);
//   if (isAcceptableFit(r, fit)) return r;
  
//   // --- 3. Rebin + shrink fit range ---
  
//   h->Rebin(2);  
//   int binMin = h->FindBin(mean - (sigmaRange+0.2)*sigma);
//   int binMax = h->FindBin(mean + (sigmaRange+0.5)*sigma);

//   fitMin = h->GetXaxis()->GetBinLowEdge(binMin);
//   fitMax = h->GetXaxis()->GetBinUpEdge(binMax);
//   // fit->SetParLimits(0, 0.0, 1e6);
//   // fit->SetParLimits(1, 0.0, 1.0);
//   // fit->SetParLimits(2, 1e-4, 0.1);
//   // fit->SetParLimits(3, 1e-4, 0.1);

//   r = h->Fit(fit, "RS M", "", fitMin, fitMax);
//   if (isAcceptableFit(r, fit)) return r;

//   // --- 4. Reseed from single exponential ---
//   TF1 single("single", "[0]*exp(-[1]*x)", fitMin, fitMax);
//   h->Fit(&single, "RQS");
  
//   fit->SetParameter(0, single.GetParameter(0));
//   fit->SetParameter(2, single.GetParameter(1));
//   fit->SetParameter(3, single.GetParameter(1));
//   fit->SetParameter(1, 0.5);

//   r = h->Fit(fit, "RS M", "", fitMin, fitMax);
//   if (isAcceptableFit(r, fit)) return r;
//   return r;  // return best attempt (even if not acceptable)
// }

// FitResult fitAndSaveBackground(
//     TH1D* hSB,
//     int binMin,
//     double sigma,
//     double mean,
//     int sigmaRange,
//     int binMax,
//     char const *tag_name,
//     char const *title,
//     string outputFileName
// )
// {
//     FitResult result{};
//     result.fittedHist = nullptr;
//     bool debug = true;
//     double massLimit = 1000.0; 

//     // 1. Clone, Rebin, and Blind the Signal Region
//     TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
    
//     // Auto-rebin based on mass to handle low stats in tails
//     if (mean > 3000) h->Rebin(10);
//     else h->Rebin(5);

//     if(debug) cout << "Inside fitting script for mean: " << mean << endl;
    
//     double blindLow = mean - sigmaRange*sigma;
//     double blindHigh = mean + sigmaRange*sigma;

//     for (int i = 1; i <= h->GetNbinsX(); ++i) {
//         double x = h->GetBinCenter(i);
//         if (x > blindLow && x < blindHigh) {
//             h->SetBinContent(i, 0.0);
//             h->SetBinError(i, 0.0);
//         }
//     }

//     // 2. Define Fit Range
//     double multiplier = (mean < 2500) ? 3.0 : 5.0; // tighter range for high mass stability
//     double fitLowX = std::max(massLimit, mean - (sigmaRange + multiplier) * sigma);
//     double fitHighX = mean + (sigmaRange + multiplier) * sigma;

//     int binFitMin = h->FindBin(fitLowX);
//     int binFitMax = h->FindBin(fitHighX);
//     double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//     double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
    
//     // 3. SEEDING: Use the edge of the sideband, NOT the blinded center
//     int seedBin = h->FindBin(blindLow - 10);
//     double seedContent = h->GetBinContent(seedBin);
//     if (seedContent <= 0) seedContent = h->GetMaximum() / 2.0;

//     double expected = h->Integral(binFitMin, binFitMax);
//     bool useDouble = expected > 25; // Increased threshold for double exp stability
//     bool useSingle = (expected >= 5 && expected <= 25);

//     if (expected < 5) {
//         double error = 0;
//         result.backgroundYield = hSB->IntegralAndError(binMin, binMax, error);
//         result.statErr = error;
//         result.modelErr = error;
//         delete h;
//         return result;
//     }

//     TF1* fit = nullptr;
//     TFitResultPtr fitRes;
//     bool usedDouble = false;
//     bool goodFit = false;
//     double x_shift = mean; 

//     // ------------------------------------------------------------
//     // DOUBLE EXPONENTIAL BLOCK
//     // ------------------------------------------------------------
//     if (useDouble) {
//         fit = new TF1("bkg_double", Form("[0]*( [1]*exp(-[2]*(x-%f)) + (1.0-[1])*exp(-[3]*(x-%f)) )", x_shift, x_shift), fitMin, fitMax);
//         fit->SetParameters(seedContent, 0.8, 0.002, 0.005);
        
//         fit->SetParLimits(0, 0, h->Integral() * 10); 
//         fit->SetParLimits(1, 0.01, 0.99); 
//         fit->SetParLimits(2, 1e-4, 0.1);
//         fit->SetParLimits(3, 1e-4, 0.1);

//         // "L" = Likelihood is MUCH more stable for low-stat tails
//         fitRes = h->Fit(fit, "RSLQN", "", fitMin, fitMax);
        
//         if (fitRes.Get() && fitRes->Status() == 0 && fitRes->CovMatrixStatus() == 3) {
//             double chi2ndf = fit->GetChisquare() / fit->GetNDF();
//             if (chi2ndf < 3.5) { // Reject if it "deviates completely"
//                 goodFit = true;
//                 usedDouble = true;
//             }
//         }
        
//         if (!goodFit) {
//             if(debug) cout << "Double Exp failed/deviated. Falling back to Single." << endl;
//             delete fit; fit = nullptr;
//             useSingle = true;
//         }
//     }

//     // ------------------------------------------------------------
//     // SINGLE EXPONENTIAL BLOCK
//     // ------------------------------------------------------------
//     if (useSingle || !goodFit) {
//         if (fit == nullptr) fit = new TF1("bkg_single", Form("[0]*exp(-[1]*(x-%f))", x_shift), fitMin, fitMax);
//         fit->SetParameters(seedContent, 0.003);
//         fit->SetParLimits(1, 1e-5, 0.1);

//         // Use Likelihood "L" for the single exp as well to prevent "blowing up" errors
//         fitRes = h->Fit(fit, "RSLQN", "", fitMin, fitMax);
        
//         if (fitRes.Get() && fitRes->Status() == 0) {
//             goodFit = true;
//         }
//         usedDouble = false;
//     }

//     // ------------------------------------------------------------
//     // FINAL CALCULATIONS & PLOTTING
//     // ------------------------------------------------------------
//     result.statErr = 0.0;
//     result.backgroundYield = hSB->IntegralAndError(binMin, binMax, result.statErr);

//     double srMin = hSB->GetXaxis()->GetBinLowEdge(binMin);
//     double srMax = hSB->GetXaxis()->GetBinUpEdge(binMax);
//     double binWidth = hSB->GetBinWidth(1);

//     if (goodFit && fitRes.Get()) {
//         result.modelErr = fit->IntegralError(srMin, srMax, fitRes->GetParams(), 
//                                              fitRes->GetCovarianceMatrix().GetMatrixArray()) / binWidth;
//     } else {
//         result.modelErr = result.backgroundYield; 
//     }

//     result.flag_goodFit = (goodFit && result.modelErr < result.backgroundYield * 1.2) ? 1 : -1;
//     result.chi2 = fit->GetChisquare();
//     result.ndf  = fit->GetNDF();

//     // Save fitted histogram
//     result.fittedHist = (TH1D*)hSB->Clone("fittedBkg");
//     result.fittedHist->Reset();
//     for (int ib = 1; ib <= hSB->GetNbinsX(); ++ib) {
//         result.fittedHist->SetBinContent(ib, fit->Eval(hSB->GetBinCenter(ib)));
//     }

//     // Call your plot saver
//     saveFitPlot(h, fit, fitMin, fitMax, h->FindBin(blindLow), h->FindBin(blindHigh),
//                 0.6, 0.85, h->GetName(), usedDouble, tag_name, expected, 
//                 result.backgroundYield, result.statErr, result.modelErr, title, outputFileName);

//     delete h;
//     delete fit;
//     return result;
// }


FitResult fitAndSaveBackground(
    TH1D* hSB,
    int binMin,
    double sigma,
    double mean,
    int sigmaRange,
    int binMax,
    char const *tag_name,
    char const *title,
    string outputFileName,
    int function_switch // 0 = Power Law, 1 = Exponential
)
{
    FitResult result{};
    result.fittedHist = nullptr;
    bool debug = true;
    double massLimit = 700.0;

    // 1. Clone and Blind the Signal Region
    TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
    h->Rebin(5);

    for (int i = 1; i <= h->GetNbinsX(); ++i) {
        double x = h->GetBinCenter(i);
        if (x > mean - sigmaRange*sigma && x < mean + sigmaRange*sigma) {
            h->SetBinContent(i, 0.0);
            h->SetBinError(i, 0.0);
        }
    }
    // 2. Define Initial Fit Range
    double multiplier = (mean < 2000) ? 5.0 : 7.0;
    
    double fitLowX = std::max(massLimit, mean - (sigmaRange + multiplier) * sigma);
    double fitHighX = mean + (sigmaRange + multiplier) * sigma;
    // if(mean>3200)
    //    fitHighX = mean + (sigmaRange+10) * sigma;
    int binFitMin = std::max(1, h->FindBin(fitLowX));
    int binFitMax = std::min(h->GetNbinsX(), h->FindBin(fitHighX));

    double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
    double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
    
    double expected = h->Integral(binFitMin, binFitMax);
    if (expected < 0.001) {
        double error = 0;
        result.backgroundYield = hSB->IntegralAndError(binMin, binMax, error);
        result.statErr = error;
        result.modelErr = error;
        result.flag_goodFit = 1;
        delete h;
        return result;
    }

    // ------------------------------------------------------------------
    // 3. Data-Driven Seeding (Dynamic Initialization)
    // ------------------------------------------------------------------
    // A. Find a safe normalization seed (look just outside the blinded region)
    int safeSeedBin = h->FindBin(mean - (sigmaRange + 0.5) * sigma);
    double normSeed = h->GetBinContent(safeSeedBin);
    if (normSeed <= 0) normSeed = expected / std::max(1, (binFitMax - binFitMin)); // Fallback

    // B. Calculate an empirical coarse slope from the left to right sideband
    int rightSeedBin = h->FindBin(mean + (sigmaRange + 0.5) * sigma);
    double y1 = h->GetBinContent(safeSeedBin);
    double y2 = h->GetBinContent(rightSeedBin);
    
    // Default safe slope if bins are empty
    double slopeSeed = (mean > 3000) ? 2.0 : 5.0; 
    
    // If we have stats, calculate the actual exponential drop between sidebands
    if (y1 > 0 && y2 > 0 && y1 > y2) {
        double x1 = h->GetBinCenter(safeSeedBin) / 1000.0;
        double x2 = h->GetBinCenter(rightSeedBin) / 1000.0;
        slopeSeed = -TMath::Log(y2 / y1) / (x2 - x1);
    }
    
    // Keep slope guess bounded to prevent crazy initializations
    if (slopeSeed < 0.1) slopeSeed = 0.5;
    if (slopeSeed > 30.0) slopeSeed = 15.0;

    // ------------------------------------------------------------------
    // 4. Define the Function Based on Switch
    // ------------------------------------------------------------------
    TF1* fit = nullptr;
    double x_shift = mean; 
    if (function_switch == 0) {
        // Single Exponential
      fit = new TF1("bkg_fit",
		    Form("[0]*exp(-(([1]/1000.0)*(x-%f))-([2]/1000000)*(x-%f)*(x-%f))",
			 x_shift, x_shift,x_shift), fitMin, fitMax);
        // fit->SetParameters(normSeed, slopeSeed);
      fit->SetParameters(normSeed, slopeSeed,-1);
      fit->SetParLimits(2, -1, 1);
      fit->SetParLimits(1, 0.01, slopeSeed*5); 
    } 
    else if (function_switch == 1) {
        // Pure Power Law
        fit = new TF1("bkg_fit", "[0] * TMath::Power(x/1000.0, -[1])", fitMin, fitMax);
        fit->SetParameters(normSeed, slopeSeed);
        fit->SetParLimits(1, 0.1, slopeSeed * 4.0); 
    } 
    else if (function_switch == 2) {
        // Dijet (Log-corrected Power Law)
        fit = new TF1("bkg_fit", "[0] * TMath::Power(x/1000.0, -[1] - [2]*TMath::Log(x/1000.0))", fitMin, fitMax);
        // p2 is a tiny correction, keep it close to 0 initially
        fit->SetParameters(normSeed, 0.001, 100);//slopeSeed, 0.05);
        fit->SetParLimits(1, 0.01, 20);//slopeSeed * 4.0);
        fit->SetParLimits(2, -2.0, 20.0); 
    } 
    else if (function_switch == 3) {
        // Hybrid (Exponential-Power)
        fit = new TF1("bkg_fit", "[0] * TMath::Power(x/1000, -[1]) * TMath::Exp(-[2]*(x/1000))", fitMin, fitMax);
        // Split the empirical slope between the power and exp terms
        fit->SetParameters(normSeed, slopeSeed * 0.5, slopeSeed * 0.5);
        fit->SetParLimits(1, 0.0001, slopeSeed * 3.0);
        fit->SetParLimits(2, 0.01, slopeSeed * 3.0);
    } 
    else if (function_switch == 4) {
        // Stretched Exponential
        fit = new TF1("bkg_fit", "[0] * TMath::Exp(-[1] * TMath::Power(x/1000.0, [2]))", fitMin, fitMax);
        fit->SetParameters(normSeed, 0, 1000);
        fit->SetParLimits(1, 0.01, slopeSeed * 5.0);
        fit->SetParLimits(2, 0.1, 3.0); // Power on the exponent should stay tight around 1
    }
    
    // 3. Define the Function Based on Switch
    //TF1* fit = nullptr;
    x_shift = mean; 
    
    // if (function_switch == 0) {
    //     // Power Law
    //     fit = new TF1("bkg_fit", "[0]*TMath::Power(x/1000.0, -[1])", fitMin, fitMax);
    //     fit->SetParameters(h->GetBinContent(h->FindBin(mean)), 5.0);
    //     fit->SetParLimits(1, 0.1, 20.0); // Keep power reasonable
    // } else {
    //     // Single Exponential
    //     fit = new TF1("bkg_fit", Form("[0]*exp(-([1]/1000.0)*(x-%f))", x_shift), fitMin, fitMax);
    //     fit->SetParameters(h->GetBinContent(h->FindBin(mean)), 2.0);
    //     fit->SetParLimits(1, 0.1, 1000.0);
    // }

    // 4. Same-Function Fallback Logic
    TFitResultPtr fitRes;
    bool goodFit = false;
    int iter = 0;
     bool badChi2 = (fit->GetNDF() <= 0 || (fit->GetChisquare() / fit->GetNDF()) > 10.0);
     bool hasHighUncertainty = false;
        for (int i = 0; i < fit->GetNpar(); ++i) {
            double val = fit->GetParameter(i);
            double err = fit->GetParError(i);
            if (std::abs(val) > 1e-6 && (err / std::abs(val)) > 0.9) hasHighUncertainty = true;
        }


     goodFit = fitRes.Get() && fitRes->CovMatrixStatus() == 3 && !hasHighUncertainty && !badChi2;
     
    while (!goodFit && iter < 3) {
        if (iter == 0) {
            // Attempt 1: Standard Fit
            fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax);
        } else if (iter == 1) {
            // Attempt 2: Improved Minimization (MINOS)
            if(debug) cout << "Attempt 2: Trying MINOS minimization." << endl;
            fitRes = h->Fit(fit, "RSME", "", fitMin, fitMax);
        } else if (iter == 2) {
            // Attempt 3: Shrink Fit Range
            if(debug) cout << "Attempt 3: Shrinking fit range." << endl;
            binFitMin = h->FindBin(mean - (sigmaRange + multiplier - 2.0)*sigma);
            fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
            fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax);
        }
        // Evaluate Fit Quality
        hasHighUncertainty = false;
        for (int i = 0; i < fit->GetNpar(); ++i) {
            double val = fit->GetParameter(i);
            double err = fit->GetParError(i);
            if (std::abs(val) > 1e-6 && (err / std::abs(val)) > 0.9) hasHighUncertainty = true;
        }

        badChi2 = (fit->GetNDF() <= 0 || (fit->GetChisquare() / fit->GetNDF()) > 10.0);
        
        goodFit = fitRes.Get() && fitRes->CovMatrixStatus() == 3 && !hasHighUncertainty && !badChi2;
        iter++;
    }

    // 5. Store Parameter Results
    for (int i = 0; i < fit->GetNpar(); ++i) {
        result.parVals.push_back(fit->GetParameter(i));
        result.parErrs.push_back(fit->GetParError(i));
    }

    // 6. Calculate Yields and Errors
    result.statErr = 0.0;
    result.backgroundYield = hSB->IntegralAndError(binMin, binMax, result.statErr);
    double binWidth = hSB->GetBinWidth(1);

    if (goodFit && fitRes.Get()) {
        result.modelErr = fit->IntegralError(hSB->GetXaxis()->GetBinLowEdge(binMin), 
                                             hSB->GetXaxis()->GetBinUpEdge(binMax), 
                                             fitRes->GetParams(), 
                                             fitRes->GetCovarianceMatrix().GetMatrixArray()) / binWidth;
    } else {
        result.modelErr = result.statErr; 
    }

    result.flag_goodFit = (goodFit && result.modelErr < result.backgroundYield * 1.5) ? 1 : -1;
    result.chi2 = fit->GetChisquare();
    result.ndf  = fit->GetNDF();
result.pval = (result.ndf > 0) ? TMath::Prob(result.chi2, result.ndf) : 0;

    // --- RESTORED: Save fitted histogram for plotting ---
    result.fittedHist = (TH1D*)h->Clone("fittedBkg");
    result.fittedHist->Reset();
    for (int ib = 1; ib <= hSB->GetNbinsX(); ++ib) {
        result.fittedHist->SetBinContent(ib, fit->Eval(hSB->GetBinCenter(ib)));
    }

    // --- RESTORED: Save the fit plot ---
    saveFitPlot(h, fit, fitMin, fitMax, h->FindBin(mean - sigmaRange*sigma), h->FindBin(mean + sigmaRange*sigma),
                0.6, 0.85, h->GetName(), false, tag_name, expected, 
                result.backgroundYield, result.statErr, result.modelErr, title, outputFileName);
    delete h;
    delete fit;
    return result;
}
// FitResult fitAndSaveBackground(
//     TH1D* hSB,
//     int binMin,
//     double sigma,
//     double mean,
//     int sigmaRange,
//     int binMax,
//     char const *tag_name,
//     char const *title,
//     string outputFileName
// )
// {
//     FitResult result{};
//     result.fittedHist = nullptr;
//     bool debug = true;
//     double massLimit = 700.0; // The hard lower limit for fitting

//     // 1. Clone, Rebin, and Blind the Signal Region
//     TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
//     h->Rebin(5);

//     if(debug) cout << "Inside fitting script for mean: " << mean << endl;
    
//     for (int i = 1; i <= h->GetNbinsX(); ++i) {
//         double x = h->GetBinCenter(i);
//         if (x > mean - sigmaRange*sigma && x < mean + sigmaRange*sigma) {
//             h->SetBinContent(i, 0.0);
//             h->SetBinError(i, 0.0);
//         }
//     }

//     // 2. Define Fit Range with the 1000.0 mass clamp
//     double multiplier = (mean < 2000) ? 5.0 : 7.0;
//     double fitLowX = std::max(massLimit, mean - (sigmaRange + multiplier) * sigma);
//     double fitHighX = mean + (sigmaRange + multiplier) * sigma;

//     int binFitMin = h->FindBin(fitLowX);
//     if (binFitMin < 1) binFitMin = 1;
//     int binFitMax = h->FindBin(fitHighX);
//     if (binFitMax > h->GetNbinsX()) binFitMax = h->GetNbinsX();

//     double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//     double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
    
//     // 3. Initial Statistics Check
//     double expected = h->Integral(binFitMin, binFitMax);
//     bool useDouble = expected > 15;
//     bool useSingle = (expected >= 5 && expected <= 15);

//     if (expected < 5) {
//         double error = 0;
//         result.backgroundYield = hSB->IntegralAndError(binMin, binMax, error);
//         result.statErr = error;
//         result.modelErr = error;
//         delete h;
//         return result;
//     }

//     TF1* fit = nullptr;
//     TFitResultPtr fitRes;
//     bool usedDouble = true;
//     bool goodFit = false;
//     double x_shift = mean; // Center coordinates for numerical stability

//     // ------------------------------------------------------------
//     // DOUBLE EXPONENTIAL BLOCK
//     // ------------------------------------------------------------
//     if (useDouble) {
//         // Seed with a quick Single Exponential
//         TF1* singleSeed = new TF1("seed", "[0]*exp(-([1]/1000)*(x-[2]))", fitMin, fitMax);
//         singleSeed->SetParameters(h->GetBinContent(h->FindBin(mean)), 0.002, x_shift);
//         singleSeed->FixParameter(2, x_shift);
//         h->Fit(singleSeed, "RSQ", "", fitMin, fitMax);

// 	//        fit = new TF1("bkg_double", Form("[0]*( [1]*exp(-([2]/1000)*(x-%f)) + (1-[1])*exp(-([3]/1000)*(x-%f)) )", x_shift, x_shift), fitMin, fitMax);
// 	fit = new TF1("bkg_double",Form("[0]*(exp(-([1]/1000)*(x-%f)))", x_shift), fitMin, fitMax); 
//         fit->SetParameters(singleSeed->GetParameter(0), singleSeed->GetParameter(1));//, singleSeed->GetParameter(1) * 2.0);
        
//         fit->SetParLimits(0, 0, h->Integral() * 100); 
//         fit->SetParLimits(1, 0.01, 10000);
//         double maxSlope = (mean > 3000) ? 5000 : 10000;
//         //fit->SetParLimits(2, 1, maxSlope); 
//->SetParLimits(3, 1e-4, maxSlope);

//         fitRes = h->Fit(fit, "RS", "", fitMin, fitMax);
// 	goodFit = isAcceptableFit(fitRes, fit);
// 	int iter=0;
//         // Safety Checks for Double Exponential
// 	  bool hasHighUncertainty = false;
// 	  for (int i = 0; i < fit->GetNpar(); ++i) {
// 	    double val = fit->GetParameter(i);
// 	    double err = fit->GetParError(i);
	    
// 	    if (std::abs(val) > 1e-6 && (err / std::abs(val)) > 0.5) {
// 	      cout << "WARNING: Parameter " << i << " (" << fit->GetParName(i)
// 		   << ") has extremely high uncertainty (" << err << " for value " << val << ")." << endl;
// 	      hasHighUncertainty = true;
// 	    }
// 	  }
// 	  bool badChi2 = false;
// 	  int current_ndf = fit->GetNDF();
// 	  double chi2 = fit->GetChisquare();
// 	  if ((current_ndf <= 0) || chi2/current_ndf>10) {                                                                                                                                          
// 	    cout << "WARNING: NDF is " << current_ndf << ". Fit is unconstrained. Forcing failure." << endl;                                                              
// 	    badChi2=true;  }                                                                                                                                                                       


// 	  bool hitLimit = hasHighUncertainty;
// 	  goodFit = fitRes.Get()  && fitRes->CovMatrixStatus() == 3  && !hitLimit && fitRes->Edm() < 1e-3 && !badChi2;
// 	  if(debug)
// 	    cout<<"Checking if goodFIT was successful in first attempt "<<"\t"<<goodFit<<"\t"<<useSingle<<endl;
// 	  while (!goodFit && !useSingle) {
// 	  fit->SetNpx(1000);
	  
// 	  binFitMin = h->FindBin(mean - (sigmaRange+0.5+iter)*sigma);
// 	  binFitMax = h->FindBin(mean + (sigmaRange+1.5+iter)*sigma);
// 	  fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
// 	  fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
// 	  if(iter<1)
// 	    fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax);
// 	  else if (iter==1)
// 	    fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax);
// 	  else if (iter>1)
// 	    fitRes = h->Fit(fit, "RSME", "", fitMin, fitMax);
// 	  goodFit = fitRes.Get()  && fitRes->CovMatrixStatus() == 3   && fitRes->Edm() < 1e-3;//isAcceptableFit(fitRes, fit);
// 	  hasHighUncertainty = false;
// 	  for (int i = 0; i < fit->GetNpar(); ++i) {
//             double val = fit->GetParameter(i);
//             double err = fit->GetParError(i);
	    
//             if (std::abs(val) > 1e-6 && (err / std::abs(val)) > 0.7) {
//               // cout << "WARNING: Parameter " << i << " (" << fit->GetParName(i)
//               //      << ") has extremely high uncertainty (" << err << " for value " << val << ")." << endl;
//               hasHighUncertainty = true;
//             }}
// 	    hitLimit = hasHighUncertainty;
// 	    badChi2 = false;
// 	     current_ndf = fit->GetNDF();
//            chi2 = fit->GetChisquare();
// 	      if ((current_ndf <= 0) || chi2/current_ndf>10) {                                                                                                              
//             cout << "WARNING: NDF is " << current_ndf << ". Fit is unconstrained. Forcing failure." << endl;
//             badChi2=true; }                                                                                                                                              
// 	  if(goodFit && !hitLimit && !badChi2 ) break;	  
// 	  iter++;
// 	  if(iter > 4) break;
// 	}
	
// 	for (int i = 0; i < fit->GetNpar(); ++i) {
//             double val = fit->GetParameter(i);
//             double err = fit->GetParError(i);
//             if (std::abs(val) > 1e-6 && (err / std::abs(val)) > 0.9) {
//               cout << "WARNING: Parameter " << i << " (" << fit->GetParName(i)                                                                                            
//                    << ") has extremely high uncertainty (" << err << " for value " << val << ")." << endl;                                                                
//               hasHighUncertainty = true;
//             }}
// 	hitLimit = hasHighUncertainty;
// 	   badChi2 = false;
//              current_ndf = fit->GetNDF();
//            chi2 = fit->GetChisquare();
//               if ((current_ndf <= 0) || chi2/current_ndf>10) {
//             cout << "WARNING: NDF is " << current_ndf << ". Fit is unconstrained. Forcing failure." << endl;
//             badChi2=true; }

//         if (goodFit && !hitLimit && !badChi2){///fitRes.Get()  && fitRes->CovMatrixStatus() == 3   && fitRes->Edm() < 1e-3) {
// 	  //goodFit = true;
//             usedDouble = true;
//         } else {
// 	  if(debug) cout << "Double Exp failed/degenerate. Falling back to Single." << fitRes.Get()<<"\t"<<fitRes->Status()<<"\t"<<fitRes->CovMatrixStatus()<<"\t"<<hitLimit<<"\t"<<endl;
	    
//             delete fit; fit = nullptr;
//             useSingle = true;
//         }
//         delete singleSeed;
//     }

//     usedDouble = false;
//     // ------------------------------------------------------------
//     // SINGLE EXPONENTIAL BLOCK (Initial or Fallback)
//     // ------------------------------------------------------------
//     if (useSingle || !goodFit) {
//         // Redefine range for single exponential (usually needs slightly less tail)
//         double sLowX = std::max(massLimit, mean - (sigmaRange + 6) * sigma);
//         double sHighX = mean + (sigmaRange + 6.0) * sigma;
//         fitMin = h->GetXaxis()->GetBinLowEdge(h->FindBin(sLowX));
//         fitMax = h->GetXaxis()->GetBinUpEdge(h->FindBin(sHighX));

//         if (fit == nullptr) fit = new TF1("bkg_single", Form("[0]*exp(-([1]/1000)*(x-%f))", x_shift), fitMin, fitMax);
//         fit->SetParameters(h->GetBinContent(h->FindBin(mean)), 0.005);
//         fit->SetParLimits(1, 1, 1000);

//         fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax);
//         if (fitRes.Get() && fitRes->Status() == 0) goodFit = true;
//         usedDouble = false;
//     }

//     // ------------------------------------------------------------
//     // FINAL CALCULATIONS
//     // ------------------------------------------------------------
//     result.statErr = 0.0;
//     result.backgroundYield = hSB->IntegralAndError(binMin, binMax, result.statErr);

//     // Propagate Model Uncertainty using IntegralError
//     double srMin = hSB->GetXaxis()->GetBinLowEdge(binMin);
//     double srMax = hSB->GetXaxis()->GetBinUpEdge(binMax);
//     double binWidth = hSB->GetBinWidth(1);

//     if (goodFit && fitRes.Get()) {
//         result.modelErr = fit->IntegralError(srMin, srMax, fitRes->GetParams(), 
//                                              fitRes->GetCovarianceMatrix().GetMatrixArray()) / binWidth;
//     } else {
//       result.modelErr = result.statErr;//backgroundYield; // Conservative fallback
//     }

//     // Final Validation Flags
//     result.flag_goodFit = (goodFit && result.modelErr < result.backgroundYield * 1.5) ? 1 : -1;
//     result.chi2 = fit->GetChisquare();
//     result.ndf  = fit->GetNDF();
//     result.pval = (result.ndf > 0) ? TMath::Prob(result.chi2, result.ndf) : 0;

//     // Save fitted histogram for plotting
//     result.fittedHist = (TH1D*)h->Clone("fittedBkg");
//     result.fittedHist->Reset();
//     for (int ib = 1; ib <= hSB->GetNbinsX(); ++ib) {
//         result.fittedHist->SetBinContent(ib, fit->Eval(hSB->GetBinCenter(ib)));
//     }

//     saveFitPlot(h, fit, fitMin, fitMax, h->FindBin(mean - sigmaRange*sigma), h->FindBin(mean + sigmaRange*sigma),
//                 0.6, 0.85, h->GetName(), usedDouble, tag_name, expected, 
//                 result.backgroundYield, result.statErr, result.modelErr, title, outputFileName);

//     delete h;
//     delete fit;
//     return result;
// }

// FitResult fitAndSaveBackground(
//     TH1D* hSB,
//     int binMin,
//     double sigma,
//     double mean,
//     int sigmaRange,
//     int binMax,
//     char const *tag_name,
//     char const *title,
//     string outputFileName
// )
// {
//   FitResult result{};
//   result.fittedHist = nullptr;

//   // ------------------------------------------------------------
//   // Clone + rebin + blind SR
//   // ------------------------------------------------------------
//   TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
//   h->Rebin(5);
//   bool debug = true;
//   if(debug)
//     cout<<"inside fitting script "<<endl;
    
//   for (int i = 1; i <= h->GetNbinsX(); ++i) {
//     double x = h->GetBinCenter(i);
//     if (x > mean - sigmaRange*sigma && x < mean + sigmaRange*sigma) {
//       h->SetBinContent(i, 0.0);
//       h->SetBinError(i, 0.0);
//     }
//   }

//   int b1b = h->FindBin(mean - (sigmaRange+2.5)*sigma);
//   int b2b = h->FindBin(mean + (sigmaRange+2.5)*sigma);
  
//   double multiplier = 7;
//   double minmultiplier = 0;
  
//   int binFitMin = h->FindBin(mean - (sigmaRange + multiplier + minmultiplier)*sigma);
//   int binFitMax = h->FindBin(mean + (sigmaRange + multiplier+minmultiplier)*sigma);
//   double fitXMin_requested = mean - (sigmaRange + multiplier + minmultiplier) * sigma;
//   if (fitXMin_requested < 1000.0) {
//       fitXMin_requested = 1000.0;
//   }
//   binFitMin = h->FindBin(fitXMin_requested);

//   if (binFitMin < 1) binFitMin = 1;
//   int blindMinBin = h->FindBin(mean - sigmaRange*sigma);
//   int blindMaxBin = h->FindBin(mean + sigmaRange*sigma);

//   int unblindedBins = (blindMinBin - binFitMin) + (binFitMax - blindMaxBin);
//   if(debug)
//     cout<<"blinded bins "<<"\t"<<b1b<<"\t"<<b2b<<"\t"<<binFitMin<<"\t"<<binFitMax<<endl;

//   // Dynamically expand fit range if too few bins
//   while (unblindedBins < 10) {
//       bool expanded = false;
//       // if (binFitMin > 1) {
//       //     binFitMin--;
//       //     expanded = true;
//       // }
//       if (binFitMax < h->GetNbinsX()) {
//           binFitMax++;
//           expanded = true;
//       }
//       if (!expanded) break; 
//       unblindedBins = (blindMinBin - binFitMin) + (binFitMax - blindMaxBin);
//   }

//   double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//   double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//   double expected = h->Integral(binFitMin, binFitMax);
  
//   bool useDouble = expected > 15;
//   bool useSingle = (expected >= 5 && expected <= 15);
//   if(debug)
//     cout<<"checks" <<"\t"<< fitMin <<"\t"<<fitMax<<"\t"<<useDouble<<"\t"<<useSingle<<"\t"<<expected<<endl;
    
//   // Ultra-low stat: no shape
//   if (expected < 5) {
//     double error =0;
//     result.backgroundYield =hSB->IntegralAndError(binMin, binMax,error);// expected;
//     result.statErr = error;//std::sqrt(expected);
//     result.modelErr = error;//expected;
//     delete h;
//     return result;
//   }

//   TF1* fit = nullptr;
//   TFitResultPtr fitRes;

//   bool usedDouble = false;
//   bool goodFit = true;
  
//   // Define Shift Variable to stabilize Covariance Matrix
//   double x_shift = mean;

//   // ------------------------------------------------------------
//   // Double Exponential Logic with Fallbacks
//   // ------------------------------------------------------------
//   if (useDouble) {
//     // SEEDING: Fit single exponential first
//     TF1* singleFit = new TF1("singleFit", Form("[0]*exp(-[1]*(x-%f))", x_shift), fitMin, fitMax);
    
//     // Seed amplitude near x_shift
//     double seedAmp = h->GetBinContent(h->FindBin(mean));
//     if (seedAmp <= 0) seedAmp = expected / (binFitMax - binFitMin);
    
//     singleFit->SetParameters(seedAmp, 0.002);
//     h->Fit(singleFit, "RSLQ", "", fitMin, fitMax); 

//     double normSeed = singleFit->GetParameter(0);
//     double slopeSeed = singleFit->GetParameter(1);

//     fit = new TF1("bkg", Form("[0]*( [1]*exp(-[2]*(x-%f)) + (1.0-[1])*exp(-[3]*(x-%f)) )", x_shift, x_shift), fitMin, fitMax);
//     fit->SetParameters(normSeed, 0.8, slopeSeed, slopeSeed * 1.3);
    
//     // Limits
//     fit->SetParLimits(0, 0, h->Integral() * 100); 
//     fit->SetParLimits(1, 0.001, 0.998); // CRITICAL: strictly < 1.0
    
//     double maxSlope = (mean > 3000) ? 0.05 : 1.0;
//     fit->SetParLimits(2, 5e-4, maxSlope);
//     fit->SetParLimits(3, 1e-8, maxSlope);
//     if(mean>3000)
//          fit->SetParameters(normSeed, 0.5, slopeSeed, slopeSeed * 2.0);
//     // Initial Likelihood Fit
//     fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax);
//     goodFit = isAcceptableFit(fitRes, fit);

//     if (!goodFit) {
//       bool limitsRelaxed = false;
//       for (int i = 0; i < fit->GetNpar(); ++i) {
//         if (i == 1) continue; // NEVER relax the fraction parameter limits!
        
//         double low, high;
//         fit->GetParLimits(i, low, high);
//         double val = fit->GetParameter(i);
        
//         // If within 2% of boundary
//         if (abs(val - high) < 0.02 * abs(high) || abs(val - low) < 0.02 * abs(low)) {
//           if (i == 0) fit->SetParLimits(0, 0, high * 10.0); 
//           if (i == 2 || i == 3) fit->SetParLimits(i, low * 0.1, high * 2.0);
//           limitsRelaxed = true;
//         }
//       }
//       if (limitsRelaxed) {
//         fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax);
//         goodFit = isAcceptableFit(fitRes, fit);
//       }
//     }
  
//     // Try relaxing fit range slightly if still failing
//     int iter = 0;
    // while (!goodFit && !useSingle) {
    //   fit->SetNpx(1000);
      
    //   binFitMin = h->FindBin(mean - (sigmaRange+1.5)*sigma);
    //   binFitMax = h->FindBin(mean + (sigmaRange+1)*sigma);
    //   fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
    //   fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
      
    //   fitRes = h->Fit(fit, "RSE", "", fitMin, fitMax); 
    //   goodFit = isAcceptableFit(fitRes, fit);
    //   if(goodFit) break;
      
    //   iter++;
    //   if(iter > 3) break;
    // }

//     bool hitLimit = false;
    
//     // Check if the fraction parameter is pinned to the wall
//     double val_p1 = fit->GetParameter(1);
//     if (val_p1 <= 0.002 || val_p1 >1.0) hitLimit = true;

//     // // Check if slopes collapsed to exactly zero
//     double val_p2 = fit->GetParameter(2);
//     double val_p3 = fit->GetParameter(3);
//     if (val_p2 <= 2e-8 || val_p3 <= 2e-8) hitLimit = true;

//     // Check if MINUIT's Covariance Matrix is fully accurate (Status 3)
//     // 0 = not calculated, 1 = approximated, 2 = forced pos-def, 3 = accurate
//     int covStatus = fitRes->CovMatrixStatus();

//     // If the fit technically failed, hit a limit, or the matrix is garbage:
//     if (!goodFit || fitRes->Status() != 0 || hitLimit || covStatus!=3  ) {
//     //   cout << "Double exp degenerate (hit limit or bad matrix). Falling back to single." << endl;
//       useSingle = true;   // Trigger the single exp block
//       usedDouble = true;//false;
//       delete fit;        // Destroy the broken model
//       fit = nullptr;
//     } else {
//       usedDouble = true;
//       useSingle = false; // Fit is genuinely good, bypass single exp
//     }
    
//     delete singleFit;
//   }
//   // ------------------------------------------------------------
//   // Single Exponential Block (Default or Fallback)
//   // ------------------------------------------------------------
//   if (useSingle) {
    
//     if (fit == nullptr) {
//       fit = new TF1("bkg1", Form("[0]*exp(-[1]*(x-%f))", x_shift), fitMin, fitMax);
//     } else {
//      fit->SetRange(fitMin, fitMax);
//     }
//     binFitMin = h->FindBin(mean - (sigmaRange+0.5)*sigma);
//     binFitMax = h->FindBin(mean + (sigmaRange+5.5)*sigma);
//     fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//     fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//     if(mean > 3000) {
//       binFitMin = h->FindBin(mean - (sigmaRange+4.5)*sigma);
//       binFitMax = h->FindBin(mean + (sigmaRange+5.5)*sigma);
//       fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//       fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//     }

//     double seedAmp = h->GetBinContent(h->FindBin(mean));
//     if (seedAmp <= 0) seedAmp = expected / (binFitMax - binFitMin);

//     fit->SetParameters(seedAmp, 0.009);
//     fit->SetParLimits(0, 0, seedAmp * 100);
    
//     double maxSlopeSingle = (mean > 3000) ? 0.05 : 1.0;
//     fit->SetParLimits(1, 1e-8, maxSlopeSingle);
//     // if(mean<2000)
//     //   {
//     // 	binFitMin = h->FindBin(mean - (sigmaRange+0.5)*sigma);
//     // 	binFitMax = h->FindBin(mean + (sigmaRange+1.5)*sigma);
//     // 	fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//     // 	fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);

//     //   }
//     fitRes = h->Fit(fit, "RLS", "", fitMin, fitMax); 
//     goodFit = isAcceptableFit(fitRes, fit);
    
//     usedDouble = false;
//   }

//   result.statErr = 0.0;
//   result.backgroundYield = hSB->IntegralAndError(binMin, binMax, result.statErr);

//   // ------------------------------------------------------------
//   // Model uncertainty propagation (Using Shifted Coordinates)
//   // ------------------------------------------------------------
//   double modelErr2 = 0.0;
//   TMatrixDSym cov = fitRes->GetCovarianceMatrix();
//   for (int i = 0; i < cov.GetNrows(); ++i)
//     if (cov(i,i) < 1e-12) cov(i,i) = 1e-12; // prevent tiny/negative diag
    
//   for (int ib = binMin; ib <= binMax; ++ib) {
//     double x = hSB->GetBinCenter(ib);
//     double x_eval = x - x_shift; // CRITICAL: evaluate derivate at shifted x
//     double var = 0.0;

//     if (usedDouble) {
//       double p0 = fit->GetParameter(0);
//       double p1 = fit->GetParameter(1);
//       double p2 = fit->GetParameter(2);
//       double p3 = fit->GetParameter(3);

//       double d[4];
//       d[0] =  p1*exp(-p2*x_eval) + (1-p1)*exp(-p3*x_eval);
//       d[1] =  p0*(exp(-p2*x_eval) - exp(-p3*x_eval));
//       d[2] = -p0*p1*x_eval*exp(-p2*x_eval);
//       d[3] = -p0*(1-p1)*x_eval*exp(-p3*x_eval);

//       for (int i=0;i<4;++i)
//         for (int j=0;j<4;++j)
//           var += d[i]*cov(i,j)*d[j];
//     }
//     else {
//       double a = fit->GetParameter(0);
//       double b = fit->GetParameter(1);

//       double d0 = exp(-b*x_eval);
//       double d1 = -a*x_eval*exp(-b*x_eval);

//       var = d0*d0*cov(0,0) +
//             d1*d1*cov(1,1) +
//             2*d0*d1*cov(0,1);
//     }

//     if (var < 0) var = 0;
//     modelErr2 += var;
//   }

//   result.modelErr = std::sqrt(modelErr2);
//   double srMin = hSB->GetXaxis()->GetBinLowEdge(binMin);
//   double srMax = hSB->GetXaxis()->GetBinUpEdge(binMax);
//   double binWidth = hSB->GetBinWidth(1);
//   result.modelErr = fit->IntegralError(srMin, srMax, 
//                                        fitRes->GetParams(), 
//                                        fitRes->GetCovarianceMatrix().GetMatrixArray()) / binWidth;
//   if (!std::isfinite(result.modelErr)) {
//     result.modelErr = result.backgroundYield;
//   }
// result.flag_goodFit = 1;

//   bool hasHighUncertainty = false;

// //   // 1. Check if any parameter's error is absurdly high relative to its value
//   for (int i = 0; i < fit->GetNpar(); ++i) {
//     if(i==1) continue;
//       double val = fit->GetParameter(i);
//       double err = fit->GetParError(i);
      
//       If the parameter isn't practically zero, and its error is > 100% of its value
//       if (std::abs(val) > 1e-6 && (err / std::abs(val)) > 1.0) {
//           cout << "WARNING: Parameter " << i << " (" << fit->GetParName(i) 
//                << ") has extremely high uncertainty (" << err << " for value " << val << ")." << endl;
//           hasHighUncertainty = true;
//       }
//   }
//   if(hasHighUncertainty){ //result.modelErr > result.backgroundYield) {
//     result.modelErr = result.statErr ;//backgroundYield;
//      cout<<" Critical : modeling error is high  : "<<"\t"<<result.modelErr<<"\t"<<result.backgroundYield<<"\t"<<result.statErr<<endl;
//      result.flag_goodFit = -1;
//   }

//   int current_ndf = fit->GetNDF();
//   if (current_ndf <= 0) {
//       cout << "WARNING: NDF is " << current_ndf << ". Fit is unconstrained. Forcing failure." << endl;
//       result.flag_goodFit = -1;

//   }
  
//   //  result.flag_goodFit = 1;
//   if(!cov.IsValid() || !goodFit) {
//     cout << " The FIT has Failed with model error " << result.modelErr 
//          << "\tUsing Stat error as modeling error" << result.statErr <<endl;
//     result.modelErr = result.statErr;
//     result.flag_goodFit = -1;
//   }
  
//   // ------------------------------------------------------------
//   // Fit statistics
//   // ------------------------------------------------------------
//   result.chi2 = fit->GetChisquare();
//   result.ndf  = fit->GetNDF();
//   result.pval = TMath::Prob(result.chi2, result.ndf);

//   // ------------------------------------------------------------
//   // Save fitted histogram
//   // ------------------------------------------------------------
//   result.fittedHist = (TH1D*)h->Clone("fittedBkg");
//   result.fittedHist->Reset();
  
//   for (int ib = binMin; ib <= binMax; ++ib) {
//     double x = hSB->GetBinCenter(ib);
//     result.fittedHist->SetBinContent(ib, fit->Eval(x));
//   }
  
//   b1b = h->FindBin(mean - sigmaRange*sigma);
//   b2b = h->FindBin(mean + sigmaRange*sigma); 
  
//   saveFitPlot(h, fit, fitMin, fitMax,
//               b1b, b2b,
//               0.6, 0.85,
//               h->GetName(), usedDouble, tag_name, expected, 
//               result.backgroundYield, result.statErr, result.modelErr, 
//               title, outputFileName);

//   delete fit;
//   delete h; // Clean up cloned histogram
//   return result;
// }
// FitResult fitAndSaveBackground(
//     TH1D* hSB,
//     int binMin,
//     double sigma,
//     double mean,
//     int sigmaRange,
//     int binMax,
//     char const *tag_name,
//     char const *title,
//     string outputFileName
// )
// {
//   FitResult result{};
//   result.fittedHist = nullptr;

//   // ------------------------------------------------------------
//   // Clone + rebin + blind SR
//   // ------------------------------------------------------------
//   TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
//   h->Rebin(5);
//   bool debug = true;
//   if(debug)
//     cout<<"inside fitting script "<<endl;
//   for (int i = 1; i <= h->GetNbinsX(); ++i) {
//     double x = h->GetBinCenter(i);
//     if (x > mean - sigmaRange*sigma && x < mean + sigmaRange*sigma) {
//       h->SetBinContent(i, 0.0);
//       h->SetBinError(i, 0.0);
//     }
//   }

//   int b1b = h->FindBin(mean - (sigmaRange+
// 			       2.5)*sigma);
//   int b2b = h->FindBin(mean + (sigmaRange+2.5)*sigma);
//   double multiplier = 2.5;
//   double minmultiplier = 0;
//   if(mean>3000)
//     minmultiplier = 4;
    
//   int binFitMin = h->FindBin(mean - (sigmaRange + multiplier+minmultiplier)*sigma);
//   int binFitMax = h->FindBin(mean + (sigmaRange + multiplier)*sigma);

//   int blindMinBin = h->FindBin(mean - sigmaRange*sigma);
//   int blindMaxBin = h->FindBin(mean + sigmaRange*sigma);

//   int unblindedBins = (blindMinBin - binFitMin) + (binFitMax - blindMaxBin);
//     if(debug)
//       cout<<"blinded bins "<<"\t"<<b1b<<"\t"<<b2b<<"\t"<<binFitMin<<"\t"<<binFitMax<<endl;

//   while (unblindedBins < 10) {
//       bool expanded = false;
      
//       if (binFitMin > 1) {
//           binFitMin--;
//           expanded = true;
//       }
//       if (binFitMax < h->GetNbinsX()) {
//           binFitMax++;
//           expanded = true;
//       }
      
//       if (!expanded) break; 
      
//       unblindedBins = (blindMinBin - binFitMin) + (binFitMax - blindMaxBin);
//   }

//   // binFitMax = h->FindBin(mean + (sigmaRange + 8)*sigma);

//   double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//   double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//   // if(mean>=3600)
//   //   fitMax = h->GetXaxis()->GetBinUpEdge(blindMinBin);
//   double expected = h->Integral(b1b, b2b);

//   bool useDouble = expected > 25;
//   bool useSingle = (expected >= 5 && expected <= 25);

//   if(debug)
//     cout<<"checks" <<"\t"<< fitMin <<"\t"<<fitMax<<"\t"<<useDouble<<"\t"<<useSingle<<"\t"<<expected<<endl;
//   // Ultra-low stat: no shape
//   if (expected < 5) {
//     result.backgroundYield = expected;
//     result.statErr = std::sqrt(expected);
//     result.modelErr = expected;
//     return result;
//   }

//   // ------------------------------------------------------------
//   // Fit range
//   // ------------------------------------------------------------
//   // int binFitMin = h->FindBin(mean - (sigmaRange+2.5)*sigma);
//   // int binFitMax = h->FindBin(mean + (sigmaRange+2.5)*sigma);

//   // double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//   // double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
  
//   TF1* fit = nullptr;
//   TFitResultPtr fitRes;

//   bool usedDouble = false;
//   bool goodFit = true;

//   // ------------------------------------------------------------
//   // Double Exponential Logic with Fallbacks
//   // ------------------------------------------------------------
//   if (useDouble) {
//     // SEEDING: Fit single exponential first to get stable starting parameters
//     TF1* singleFit = new TF1("singleFit", "[0]*exp(-[1]*x)", fitMin, fitMax);
//     singleFit->SetParameters(h->Integral(), 0.002);
//     h->Fit(singleFit, "RSLQ", "", fitMin, fitMax); // L = Likelihood, Q = Quiet

//     double normSeed = singleFit->GetParameter(0);
//     double slopeSeed = singleFit->GetParameter(1);

//     fit = new TF1("bkg", "[0]*( [1]*exp(-[2]*x) + (1.0-[1])*exp(-[3]*x) )", fitMin, fitMax);
//     //fit->FixParameter(4, 600); 
//     fit->SetParameters(normSeed, 0.8, slopeSeed, slopeSeed * 1.3,600);
//     //fit->SetParameters(h->Integral(), 0.9, 0.005, 0.001);
//     // Limits: Keep fraction strictly between 0 and 1, relax others
//     fit->SetParLimits(0, 0, 0);//h->Integral()*10);
//     fit->SetParLimits(1, 0.01, 1.0); 
//     fit->SetParLimits(2, 1e-6, 1.0);
//     // if(mean>3000){
//     //   fit->SetParLimits(1, 1e-6,
//     // 			3.0);
//     //   fit->SetParLimits(2, 1e-12, 1.1);
//     // }
//     fit->SetParLimits(3, 1e-6, 1.0);
//     double maxSlope = (mean > 3000) ? 0.05 : 1.0; 
//     fit->SetParLimits(2, 1e-8, maxSlope);
//     fit->SetParLimits(3, 1e-8, maxSlope);
//     //fit->SetParameter(4, 600);

//     // Initial Likelihood Fit
//     fitRes = h->Fit(fit, "RSL ", "", fitMin, fitMax);
//     goodFit = isAcceptableFit(fitRes, fit);

//     if (!goodFit) {
//       bool limitsRelaxed = false;
//       for (int i = 0; i < fit->GetNpar(); ++i) {
//         if (i == 1) continue; // Never relax the fraction parameter limits!
        
//         double low, high;
//         fit->GetParLimits(i, low, high);
//         double val = fit->GetParameter(i);
        
//         // If within 1% of boundary
//         if (abs(val - high) < 0.02 * abs(high) || abs(val - low) < 0.02 * abs(low)) {
//           if (i == 0) fit->SetParLimits(0, 0, high * 10.0); 
//           if (i == 2 || i == 3) fit->SetParLimits(i, low * 0.1, high * 2.0);
//           limitsRelaxed = true;
//         }
//       }
//       // Refit if we gave MINUIT more room
//       if (limitsRelaxed) {
//         fitRes = h->Fit(fit, "RS ", "", fitMin, fitMax);
//         goodFit = isAcceptableFit(fitRes, fit);
//       }
//     }
  
//     // // FALLBACK 2: Physical Degeneracy Check on Fraction (p1)
//     double p1 = fit->GetParameter(1);
//     double p1_low, p1_high;
//     fit->GetParLimits(1, p1_low, p1_high);
//     int i =0;
//     while (!goodFit & !useSingle){
//       fitRes = h->Fit(fit, "RSL ", "", fitMin, fitMax); // MIGRAD                                                                                                                                                
//       fit->SetNpx(1000);
//       goodFit = isAcceptableFit(fitRes, fit);
//       if(goodFit) break;
//       //fit->SetParLimits(0, 0.0, 1e6);
//       fit->SetParLimits(1, 0.0, 1.0);
//       fit->SetParLimits(2, 1e-4, 0.1);
//       fit->SetParLimits(3, 1e-4, 0.1);
//       if(mean>3000)
	
// 	fit->SetParLimits(2, 1e-12, 1);
//       binFitMin = h->FindBin(mean - (sigmaRange+1)*sigma);
//       binFitMax = h->FindBin(mean + (sigmaRange+1.5)*sigma);
//       fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//       fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//       fitRes = h->Fit(fit, "RS ", "", fitMin, fitMax);
//       goodFit = isAcceptableFit(fitRes, fit);
//       if(goodFit) break;
//       i++;
//       if(i>3) break;
//     }
//     p1 = fit->GetParameter(1);

//     // If the fit still failed, or the fraction hit the wall (collapsing the double exp)
//     if (!goodFit || fitRes->Status() != 0){// || p1 >= p1_high * 0.98 || p1 <= p1_low * 1.02) {
//       cout << "Double exponential model collapsed or failed. Falling back to single exponential." << endl;
//       useSingle = true;  // Trigger the single exp block below
//       usedDouble = false;
//       delete fit;        // Destroy the failed model
//       fit = nullptr;
//     } else {
//       usedDouble = true;
//       useSingle = false; // Fit succeeded, bypass single exp block
//     }
    
//     delete singleFit;
//   }

//   // ------------------------------------------------------------
//   // Single Exponential Block (Default or Fallback)
//   // ------------------------------------------------------------
//   if (useSingle) {
//     if(mean > 3000){
//       binFitMin = h->FindBin(mean - (sigmaRange+6)*sigma);
//       binFitMax = h->FindBin(mean + (sigmaRange+2.5)*sigma);
//       fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//       fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//     }

//     // 2. Instantiate or update the TF1 range
//     if (fit == nullptr) {
//       fit = new TF1("bkg1", "[0]*exp(-[1]*x)", fitMin, fitMax);
//     } else {
//       fit->SetRange(fitMin, fitMax);
//     }

//     fit->SetParameters(h->Integral(), 0.003);
    
//     // Prevent floating point underflows here as well
//     fit->SetParLimits(0, 0, h->Integral() * 100);
//     double maxSlopeSingle = (mean > 3000) ? 0.05 : 1.0;
//     fit->SetParLimits(1, 1e-8, maxSlopeSingle);

//     fitRes = h->Fit(fit, "RSL", "", fitMin, fitMax); 
//     goodFit = isAcceptableFit(fitRes, fit);
//     usedDouble = false;
    
//     // if (fit == nullptr) {
//     //   fit = new TF1("bkg1", "[0]*exp(-[1]*x)", fitMin, fitMax);
//     // }
//     // if(mean >3000){
//     //    binFitMin = h->FindBin(mean - (sigmaRange+6)*sigma);
//     //   binFitMax = h->FindBin(mean + (sigmaRange+2.5)*sigma);
//     //   fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//     //   fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//     // }
//     // fit->SetParameters(h->Integral(), 0.003);
//     // // Widened limits to prevent boundary collisions
//     // fit->SetParLimits(0, 0, 0);//1e17);
//     // fit->SetParLimits(1, 1e-6, 1.0);
//     // if(mean>3000)
//     //    fit->SetParLimits(1, 1e-12, 1.0);
//     // // Use Likelihood flag "L"
//     // fitRes = h->Fit(fit, "RS", "", fitMin, fitMax); 
//     // goodFit = isAcceptableFit(fitRes, fit);
//     // usedDouble = false;
//   }

//   result.statErr = 0.0;
//   result.backgroundYield = hSB->IntegralAndError(binMin, binMax, result.statErr);

//   // ------------------------------------------------------------
//   // Model uncertainty propagation
//   // ------------------------------------------------------------
//   double modelErr2 = 0.0;
//   TMatrixDSym cov = fitRes->GetCovarianceMatrix();
//   for (int i = 0; i < cov.GetNrows(); ++i)
//     if (cov(i,i) < 1e-12) cov(i,i) = 1e-12; // prevent tiny/negative diag
    
//   for (int ib = binMin; ib <= binMax; ++ib) {
//     double x = hSB->GetBinCenter(ib);
//     //    x = x - 600;
//     double var = 0.0;

//     if (usedDouble) {
//       double p0 = fit->GetParameter(0);
//       double p1 = fit->GetParameter(1);
//       double p2 = fit->GetParameter(2);
//       double p3 = fit->GetParameter(3);

//       double d[4];
//       d[0] =  p1*exp(-p2*x) + (1-p1)*exp(-p3*x);
//       d[1] =  p0*(exp(-p2*x) - exp(-p3*x));
//       d[2] = -p0*p1*x*exp(-p2*x);
//       d[3] = -p0*(1-p1)*x*exp(-p3*x);

//       for (int i=0;i<4;++i)
//         for (int j=0;j<4;++j)
//           var += d[i]*cov(i,j)*d[j];
//     }
//     else {
//       double a = fit->GetParameter(0);
//       double b = fit->GetParameter(1);

//       double d0 = exp(-b*x);
//       double d1 = -a*x*exp(-b*x);

//       var = d0*d0*cov(0,0) +
//             d1*d1*cov(1,1) +
//             2*d0*d1*cov(0,1);
//     }

//     if (var < 0) var = 0;
//     modelErr2 += var;
//   }

//   result.modelErr = std::sqrt(modelErr2);

//   if (!std::isfinite(result.modelErr)) {
//     result.modelErr = result.backgroundYield;
//   }
  
//   if(result.modelErr > result.backgroundYield) {
//      result.modelErr = result.backgroundYield;
//      cout<<" Critical : modeling error is high  : "<<"\t"<<result.modelErr<<"\t"<<result.backgroundYield<<"\t"<<result.statErr<<endl;
//      //goodFit = false;
//   }

//   int current_ndf = fit->GetNDF();
//     if (current_ndf <= 0) {
//         cout << "WARNING: NDF is " << current_ndf << ". Fit is unconstrained. Forcing failure." << endl;
// 	// goodFit = false;
//     }
//   result.flag_goodFit = 1;
//   if(!cov.IsValid() || !goodFit) {
//     cout << " The FIT has Failed with model error " << result.modelErr 
//          << "\tUsing Stat error as modeling error" << result.statErr <<endl;
//     result.modelErr = result.statErr;
//     result.flag_goodFit = -1;
//   }
  
//   // ------------------------------------------------------------
//   // Fit statistics
//   // ------------------------------------------------------------
//   result.chi2 = fit->GetChisquare();
//   result.ndf  = fit->GetNDF();
//   result.pval = TMath::Prob(result.chi2, result.ndf);

//   // ------------------------------------------------------------
//   // Save fitted histogram
//   // ------------------------------------------------------------
//   result.fittedHist = (TH1D*)h->Clone("fittedBkg");
//   result.fittedHist->Reset();
  
//   for (int ib = binMin; ib <= binMax; ++ib) {
//     double x = hSB->GetBinCenter(ib);
//     result.fittedHist->SetBinContent(ib, fit->Eval(x));
//   }
  
//   b1b = h->FindBin(mean - sigmaRange*sigma);
//   b2b = h->FindBin(mean + sigmaRange*sigma); 
  
//   saveFitPlot(h, fit, fitMin, fitMax,
//               b1b, b2b,
//               0.6, 0.85,
//               h->GetName(), usedDouble, tag_name, expected, 
//               result.backgroundYield, result.statErr, result.modelErr, 
//               title, outputFileName);

//   delete fit;
//   return result;
// }
// FitResult fitAndSaveBackground(
//     TH1D* hSB,
//     int binMin,
//     double sigma,
//     double mean,
//     int sigmaRange,
//     int binMax,
//     char const *tag_name,
//     char const *title,
//     string outputFileName
// )
// {
//   FitResult result{};
//   result.fittedHist = nullptr;

//   // ------------------------------------------------------------
//   // Clone + rebin + blind SR
//   // ------------------------------------------------------------
//   TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
//   h->Rebin(5);

//   for (int i = 1; i <= h->GetNbinsX(); ++i) {
//     double x = h->GetBinCenter(i);
//     if (x > mean - sigmaRange*sigma && x < mean + sigmaRange*sigma) {
//       h->SetBinContent(i, 0.0);
//       h->SetBinError(i, 0.0);
//     }
//   }

//   //  hSB->Rebin(4);
//   int b1b = h->FindBin(mean- (sigmaRange+2.5)*sigma);
//   int b2b = h->FindBin(mean + (sigmaRange+2.5)*sigma);
//   double expected = h->Integral(b1b, b2b);

//   bool useDouble = expected > 25;
//   bool useSingle = (expected >= 5 && expected <= 25);

//   // Ultra-low stat: no shape
//   if (expected < 5) {
//     result.backgroundYield = expected;
//     result.statErr = std::sqrt(expected);
//     result.modelErr = expected;
//     return result;
//   }

//   // ------------------------------------------------------------
//   // Fit range
//   // ------------------------------------------------------------
//   int binFitMin = h->FindBin(mean - (sigmaRange+2.5)*sigma);
//   int binFitMax = h->FindBin(mean + (sigmaRange+2.5)*sigma);

//   double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//   double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
//   TF1* fit = nullptr;
//   TFitResultPtr fitRes;

//   bool usedDouble = false;
//   bool goodFit = true;
//   if (useDouble) {
//     fit = new TF1("bkg",
//       "[0]*( [1]*exp(-[2]*x) + (1-[1])*exp(-[3]*x) )",
//       fitMin, fitMax);
//     fit->SetParameters(h->Integral(), 0.9, 0.005, 0.001);
//     fit->SetParLimits(0, 0, 1e8);
//     fit->SetParLimits(1, 0.0, 2.0);
//     fit->SetParLimits(2, 1e-4, 0.08);
//     fit->SetParLimits(3, 1e-6, 0.08);
//     fitRes = h->Fit(fit, "RS","", fitMin, fitMax);//smartFit(h, fit, fitMin, fitMax,mean,sigma, sigmaRange);
//     goodFit = isAcceptableFit(fitRes, fit);

//     // Check if p0 (normalization) or p2/p3 (slopes) are at limits
//     if(!goodFit){
//     for (int i = 0; i < fit->GetNpar(); ++i) {
//       double low, high;
//       fit->GetParLimits(i, low, high);
//       double val = fit->GetParameter(i);
      
//       // If within 1% of the boundary
//       if (abs(val - high) < 0.01 * abs(high) || abs(val - low) < 0.01 * abs(low)) {
//         // Double the range for normalization or slopes
//         if (i == 0) fit->SetParLimits(0, 0, high * 10); 
//         if (i == 2 || i == 3) fit->SetParLimits(i, low * 0.1, high * 2.0);
        
//         // Refit once limits are relaxed
//         fitRes = h->Fit(fit, "RS");
//       }
//     }
//     }
//     // double p1 = fit->GetParameter(1);
//     // double p1_low, p1_high;
//     // fit->GetParLimits(1, p1_low, p1_high);
    
//     // if (p1 >= p1_high * 0.98 || p1 <= p1_low * 1.02) {
//     //   cout << "Parameter p1 hit limit (" << p1 << "). Switching to Single Exponential." << endl;
//     //   goodFit = false; // This will trigger your fallback logic
//     // }
//     goodFit = isAcceptableFit(fitRes, fit);
//     double p1 = fit->GetParameter(1);
//     double p1_low, p1_high;
//     fit->GetParLimits(1, p1_low, p1_high);
    
//     if (p1 >= p1_high * 0.98 || p1 <= p1_low * 1.02) {
//       cout << "Parameter p1 hit limit (" << p1 << "). Switching to Single Exponential." << endl;
//       goodFit = false; // This will trigger your fallback logic
//       useSingle = true;
//     }
//     bool badDouble = false;
  //   int i =0;
  //   while(!goodFit & !useSingle){
  //     fitRes = h->Fit(fit, "RS M", "", fitMin, fitMax); // MIGRAD
  //     fit->SetNpx(1000);
  //     goodFit = isAcceptableFit(fitRes, fit);
  //     if(i>0){
  // 	  fit->SetParLimits(0, 0.0, 1e6);
  //       fit->SetParLimits(1, 0.0, 1.0);
  //       fit->SetParLimits(2, 1e-4, 0.1);
  //       fit->SetParLimits(3, 1e-4, 0.1);
  // 	//h->Rebin(2);
  // 	binFitMin = h->FindBin(mean - (sigmaRange+0.2)*sigma);
  // 	binFitMax = h->FindBin(mean + (sigmaRange+0.5)*sigma);
  // 	fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
  // 	fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);
  // 	fitRes = h->Fit(fit, "RS M", "", fitMin, fitMax);
  // 	goodFit = isAcceptableFit(fitRes, fit);
  //     }
  //     double p1 = fit->GetParameter(1);
  //     double p1_low, p1_high;
  //     fit->GetParLimits(1, p1_low, p1_high);    
  //     if (p1 >= p1_high * 0.98 || p1 <= p1_low * 1.02) {
  // 	cout << "Parameter p1 hit limit (" << p1 << "). Switching to Single Exponential." << endl;
  // 	goodFit = false; // This will trigger your fallback logic
  // 	useSingle = true;
  //     }
  //     i++;
  //     if(i>2) break;
  //    }
  //     usedDouble = true;
  // }

//   if (useSingle) {
//     fit = new TF1("bkg1",
//       "[0]*exp(-[1]*x)",
//       fitMin, fitMax);

//     fit->SetParameters(h->Integral(), 0.003);
//     fit->SetParLimits(0, 0, 1e6);
//     fit->SetParLimits(1, 1e-4, 0.02);

//     fitRes = h->Fit(fit, "RMS");
//   }

//   result.statErr = 0.0;
//   result.backgroundYield =
//     hSB->IntegralAndError(binMin, binMax, result.statErr);

//   // ------------------------------------------------------------
//   // Model uncertainty propagation
//   // ------------------------------------------------------------
//   double modelErr2 = 0.0;
//   TMatrixDSym cov = fitRes->GetCovarianceMatrix();
//   for (int i = 0; i < cov.GetNrows(); ++i)
//     if (cov(i,i) < 1e-12) cov(i,i) = 1e-12; // prevent tiny/negative diag
//   // TMatrixDSymEigen eig(cov);
//   // TVectorD eval = eig.GetEigenValues();
//   // TMatrixD evec = eig.GetEigenVectors();
  
//   // for (int i = 0; i < eval.GetNrows(); ++i)
//   //   if (eval[i] < 1e-12) eval[i] = 1e-12; // tiny floor
  
//   // cov = TMatrixDSym(evec*TMatrixD::DiagMatrix(eval)*evec.T());
//   for (int ib = binMin; ib <= binMax; ++ib) {
//     double x = hSB->GetBinCenter(ib);
//     double var = 0.0;

//     if (usedDouble) {
//       double p0 = fit->GetParameter(0);
//       double p1 = fit->GetParameter(1);
//       double p2 = fit->GetParameter(2);
//       double p3 = fit->GetParameter(3);

//       double d[4];
//       d[0] =  p1*exp(-p2*x) + (1-p1)*exp(-p3*x);
//       d[1] =  p0*(exp(-p2*x) - exp(-p3*x));
//       d[2] = -p0*p1*x*exp(-p2*x);
//       d[3] = -p0*(1-p1)*x*exp(-p3*x);

//       for (int i=0;i<4;++i)
//         for (int j=0;j<4;++j)
//           var += d[i]*cov(i,j)*d[j];
//     }
//     else {
//       double a = fit->GetParameter(0);
//       double b = fit->GetParameter(1);

//       double d0 = exp(-b*x);
//       double d1 = -a*x*exp(-b*x);

//       var =
//         d0*d0*cov(0,0) +
//         d1*d1*cov(1,1) +
//         2*d0*d1*cov(0,1);
//     }

//     if (var < 0) var =0;
//     modelErr2 += var;
//   }

//   result.modelErr = std::sqrt(modelErr2);

//   if (!std::isfinite(result.modelErr)) {
//     result.modelErr = result.backgroundYield;

//   }
//    if(result.modelErr > result.backgroundYield)
//         result.modelErr = result.backgroundYield;

//   result.flag_goodFit = 1;
//   if(!cov.IsValid() || !goodFit)
//     {
//       cout<< " The FIT has Failed with model error "<<result.modelErr<<"\t"<< "Using Stat error as modeling error"<<endl;
//       //      if (result.modelErr < result.statErr){
// 	result.modelErr = result.statErr;
// 	result.flag_goodFit = -1;//}

//     }
  
//   // ------------------------------------------------------------
//   // Fit statistics
//   // ------------------------------------------------------------
//   result.chi2 = fit->GetChisquare();
//   result.ndf  = fit->GetNDF();
//   result.pval = TMath::Prob(result.chi2, result.ndf);

//   // ------------------------------------------------------------
//   // Save fitted histogram
//   // ------------------------------------------------------------
//   result.fittedHist = (TH1D*)h->Clone("fittedBkg");
//   result.fittedHist->Reset();
  
//   for (int ib = binMin; ib <= binMax; ++ib) {
//     double x = hSB->GetBinCenter(ib);
//     result.fittedHist->SetBinContent(ib, fit->Eval(x));
//   }
//   b1b = h->FindBin(mean-sigmaRange*sigma);
//   b2b = h->FindBin(mean+sigmaRange*sigma); 
//   saveFitPlot(h, fit, fitMin, fitMax,
//               b1b, b2b,
//               0.6, 0.85,
//               h->GetName(), usedDouble, tag_name, expected,result.backgroundYield,result.statErr,result.modelErr, title, outputFileName);

//   delete fit;
//   return result;
// }

// FitResult fitAndSaveBackground(
//     TH1D* hSB,
//     int binMin,
//     double sigma,
//     double mean,
//     int binMax
//     )
// {
//   FitResult result{};
//   result.fittedHist = nullptr;

//   // ------------------------------------------------------------
//   // Clone histogram and zero out signal region
//   // ------------------------------------------------------------
//   TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
//   h->Rebin(4);
//   for (int i = 1; i <= h->GetNbinsX(); ++i) {
//     double x = h->GetBinCenter(i);
//     if (x > mean - 2*sigma && x < mean + 2*sigma) {
//       h->SetBinContent(i, 0.0);
//       h->SetBinError(i, 0.0);   // critical
//     }
//   }

//   // ------------------------------------------------------------
//   // Define sideband fit range (same spirit as Python masks)
//   // ------------------------------------------------------------
//   int binFitMin = h->FindBin(mean - 4*sigma);
//   int binFitMax = h->FindBin(mean + 4*sigma);

//   double fitMin = h->GetXaxis()->GetBinLowEdge(binFitMin);
//   double fitMax = h->GetXaxis()->GetBinUpEdge(binFitMax);

//   // ------------------------------------------------------------
//   // Define exponential fit function
//   // ------------------------------------------------------------
//   // working version
//   // TF1* fit = new TF1("doubleExp",
// // 		    "[0]*exp(-[1]*x) + [2]*exp(-[3]*x)",    800, fitMax);
// // fit->SetParameters(
// //     h->Integral(),   // N1
// //     0.005 ,           // slope1
// //     h->Integral()/50,// N2 (small tail)
// //     0.001            // slope2 (flatter)
// //   );

// // // fit->SetParameters(
// // // 		   h->GetMaximum()/10,   // [0] core norm
// // //     0.008,  // [1] core slope
// // // 		   h->GetMaximum()/100,     // [2] tail norm (small!)
// // // 		   1  // [3] tail slope (very flat)
// // // );
// // // fit->SetParLimits(0, 0, 1e8);
// // // fit->SetParLimits(1, 1e-4, 0.02);
// // // fit->SetParLimits(2, 0, 1e7);
// // // fit->SetParLimits(3, 1e-5, 0.01);

// // // Optional but recommended:
// //  fit->SetParLimits(0, 0,100000);//h->Integral()*10);
// //  fit->SetParLimits(1,0.0001,0.009);
// //  fit->SetParLimits(2,-10000,100);//h->Integral());
// //  fit->SetParLimits(3,-0.000000000000001,1);







// TF1* fit = new TF1("bkg",
//   "[0]*( [1]*exp(-[2]*x) + (1-[1])*exp(-[3]*x) )",
//   800, fitMax);
// fit->SetParameters(h->Integral(), 0.8, 0.005, 0.001);

// fit->SetParLimits(0, 0, 1e6);
// fit->SetParLimits(1, 0.0, 1.0);
// fit->SetParLimits(2, 1e-4, 0.02);
// fit->SetParLimits(3, 1e-4, 0.02);


  

 
 
// // TF1* fit = new TF1("novosibirsk", Novosibirsk, fitMin, fitMax, 3);
// // fit->SetParameters(h->GetMaximum(), mean-100, 0.05); // initial: peak, width, tail   
//   //  TF1* fit = new TF1(Form("expFit_%p", h),"[0]*(exp(-[1]*x+[2]))",fitMin,fitMax,3 );
// // TF1* fit = new TF1(Form("expFit_%p", h), "[0]*exp(-[1]*x) + [2]", fitMin, fitMax, 3);
// //   // Initial guesses 
// //   fit->SetParameters(h->GetMaximum(), 0.005,0.4);
// //   fit->SetParNames("a", "b","c");
// // TF1* fit = new TF1(Form("expFit_%p", h),
// //                    "[0]*exp((- [1]*x)) + [2]",
// //                    fitMin,
// //                    fitMax,
// //                    3);

// // // Initial guesses
// // fit->SetParameters(h->GetMaximum(), 0.005, 0.4);
// // fit->SetParNames("a", "b", "c");
// // TF1* fit = new TF1("doubleExp",
// //     "[0]*exp(-[1]*x) + [2]*exp(-[3]*x)",
// //     fitMin, fitMax);

// // fit->SetParameters(
// //     1200,   // [0] core norm
// //     0.006,  // [1] core slope
// //     50,     // [2] tail norm (small!)
// //     0.0008  // [3] tail slope (very flat)
// // );

// // // Optional but recommended:
// // fit->SetParLimits(3, 0.0003, 0.0015);


// //  TF1* fit = new TF1("expPow",
// //     "[0]*exp(-[1]*x)*pow(x/[2],-[3])",
// //     fitMin, fitMax);

// // fit->SetParameters(
// //     1e3,   // norm
// //     0.002, // exp slope
// //     1000,  // scale
// //     3.0    // power
// // );

 
// //   TF1* fit = new TF1("smoothExp",
// //     "[0]*exp(-2*x*( [1] + [2]*0.5*(1+tanh((x-[3])/[4])) ))",
// //     fitMin, fitMax);

// // fit->SetParameters(
// //     h->GetMaximum()*3, // [0] norm
// //     0.004,             // [1] base slope (low SB)
// //    -0.003,             // [2] slope reduction
// //     mean + 2*sigma,    // [3] transition center
// //     sigma              // [4] transition width
// // );

// //   double x0 = mean + 2*sigma;

// // TF1* fit = new TF1("brokenExp",
// //     "[0]*exp(-[1]*x)*(x<[2]) + "
// //     "[0]*exp(-[3]*(x))*(x>=[2])",
// //     fitMin, fitMax);

// // fit->SetParameters(
// //     h->GetMaximum()*3, // [0] norm
// //     0.004,             // [1] low-SB slope (steep)
// //     x0,                // [2] transition point
// //     0.0001              // [3] high-SB slope (flatter)
// // );

//   // TF1* fit = new TF1("expFit", "[0]*exp(-[1]*2*x)", fitMin, fitMax);
//   // fit->SetParameters(h->GetMaximum()*3, 0.004);
// // TF1* fit = new TF1(
// //     "expPow",
// //     "[0]*pow(x,[2])*exp(-[1]*x)",
// //     fitMin,
// //     fitMax
// // );

// // fit->SetParameters(h->GetMaximum(), 0.005, -1.0);
// // fit->SetParNames("a","b","c");

// // TF1* fit = new TF1(
// //     "doubleExp",
// //     "[0]*exp(-[1]*x) + [0]/2*exp(-[3]*x)",
// //     fitMin,
// //     fitMax
// // );

// //fit->SetParameters(1000,0.01,100,0.001);

//   // ------------------------------------------------------------
//   // Perform fit using sidebands only
//   // ------------------------------------------------------------
//   TFitResultPtr fitRes = h->Fit(fit, "R S"); 
//   //h->Fit(fit, "R0");     // silent first
//   // fit->FixParameter(1, 0.006); // or core slope
//   // fitRes = h->Fit(fit, "RS");

//   if (!fitRes.Get() || fitRes->Status() != 0) {
//     std::cout << "[WARN] Background fit failed for "
//               << h->GetName() << std::endl;
//     // delete fit;
//     // return result;
//   }

//   // ------------------------------------------------------------
//   // Fit quality checks
//   // ------------------------------------------------------------
//   bool badFit = false;
//   if (fit->GetNDF() <= 0) badFit = true;
//   if (fit->GetChisquare() / fit->GetNDF() > 5.0) badFit = true;

//   // ------------------------------------------------------------
//   // Compute background yield in signal region
//   // ------------------------------------------------------------
//   result.statErr = 0.0;
//   result.backgroundYield =
//       hSB->IntegralAndError(binMin, binMax, result.statErr);

//   // ------------------------------------------------------------
//   // Model uncertainty via analytic error propagation 
//   // ------------------------------------------------------------
//   TMatrixDSym cov = fitRes->GetCovarianceMatrix();

// double p0 = fit->GetParameter(0);
// double p1 = fit->GetParameter(1);
// double p2 = fit->GetParameter(2);
// double p3 = fit->GetParameter(3);

// double modelErr2 = 0.0;

// for (int ib = binMin; ib <= binMax; ++ib) {
//   double x = hSB->GetBinCenter(ib);

//   double d0 = std::exp(-p1 * x);
//   double d1 = -p0 * x * std::exp(-p1 * x);
//   double d2 = std::exp(-p3 * x);
//   double d3 = -p2 * x * std::exp(-p3 * x);

//   double var = 0.0;
//   double d[4] = {d0, d1, d2, d3};

//   for (int i = 0; i < 4; ++i) {
//     for (int j = 0; j < 4; ++j) {
//       var += d[i] * cov(i,j) * d[j];
//     }
//   }

//   if (var > 0)
//     modelErr2 += var;
// }

// result.modelErr = std::sqrt(modelErr2);

//   // TMatrixDSym cov = fitRes->GetCovarianceMatrix();

//   // double a = fit->GetParameter(0);
//   // double b = fit->GetParameter(1);
//   // double aErr = fit->GetParError(0);
//   // double bErr = fit->GetParError(1);

//   // double modelErr2 = 0.0;

//   // for (int ib = binMin; ib <= binMax; ++ib) {
//   //   double x = hSB->GetBinCenter(ib);

//   //   double dy_da = std::exp(-b * x);
//   //   double dy_db = -a * x * std::exp(-b * x);

//   //   double var =
//   //       dy_da*dy_da * aErr*aErr +
//   //       dy_db*dy_db * bErr*bErr +
//   //       2 * dy_da * dy_db * cov(0,1);

//   //   if (var > 0)
//   //     modelErr2 += var;
//   // }

//   // result.modelErr = std::sqrt(modelErr2);

//   if (badFit || !std::isfinite(result.modelErr)) {
//     std::cout << "[WARN] Rejecting unstable fit for "
//               << h->GetName() << "\t"<< "is Bad Fit" <<"\t"<<badFit<< "\t"<<"OR Model err is infinite "<<"\t"<<!std::isfinite(result.modelErr)<<std::endl;
//     result.modelErr = result.backgroundYield;
//   }

//   // ------------------------------------------------------------
//   // Fit statistics
//   // ------------------------------------------------------------
//   result.chi2 = fit->GetChisquare();
//   result.ndf  = fit->GetNDF();
//   result.pval = TMath::Prob(result.chi2, result.ndf);

//   // ------------------------------------------------------------
//   // Save fitted background histogram
//   // ------------------------------------------------------------
//   result.fittedHist = (TH1D*)h->Clone("fittedBkg");
//   result.fittedHist->Reset();

//   for (int ib = binMin; ib <= binMax; ++ib) {
//     double x = hSB->GetBinCenter(ib);
//     result.fittedHist->SetBinContent(ib, fit->Eval(x));
//     result.fittedHist->SetBinError(ib, 0.0);
//   }

//   // ------------------------------------------------------------
//   // Plot
//   // ------------------------------------------------------------
//   saveFitPlot(h, fit, fitMin, fitMax,
//               binMin, binMax,
//               0.6, 0.85,
//               h->GetName());

//   delete fit;
//   return result;
// }

// FitResult fitAndSaveBackground(TH1D* hSB, int binMin, double sigma, double mean, int binMax, const std::string& outputFileName) {
//   FitResult result;
//   result.chi2 = 0;
//   result.ndf  = 0;
//   result.pval = 0;
//   result.modelErr = 0;
//   result.backgroundYield = 0;
//   result.statErr = 0;
//   result.fittedHist = nullptr;
//     // Step 1: Create fit function
//  TH1D* h = (TH1D*)hSB->Clone(Form("%s_SB", hSB->GetName()));
//  for (int i = 1; i <= h->GetNbinsX(); ++i) {
//   double x = h->GetBinCenter(i);
//   if (x > mean - 2*sigma && x < mean + 2*sigma) {
//     h->SetBinContent(i, 0.0);
//     h->SetBinError(i, 0.0);  // critical!
//   }
// }
// int binFitMin = h->FindBin(400);                 // or your chosen lower bound
// int binFitMax = h->FindBin(mean+6*sigma);    // or your chosen upper bound

// int binLeftSB_min  = binFitMin;
// int binLeftSB_max  = binMin - 1;

// int binRightSB_min = binMax + 1;
// int binRightSB_max = binFitMax;
// double fitMin = h->GetXaxis()->GetBinLowEdge(binLeftSB_min);
// double fitMax = h->GetXaxis()->GetBinUpEdge(binRightSB_max);
// int lastGoodBin = binRightSB_max;
// for (int ib = binRightSB_max; ib >= binRightSB_min; --ib) {
//   if (h->GetBinContent(ib) >= 5) {
//     lastGoodBin = ib;
//     break;
//   }
// }
// fitMax = h->GetXaxis()->GetBinUpEdge(lastGoodBin);
// //TF1* fit = new TF1("fit","[0]*exp(-[1]*x) + [2]", fitMin, fitMax);
//  TF1* fit = new TF1("exp2", "[0]*exp(-[1]*x)+ (x-[2])", fitMin, fitMax);
// TF1* fit = new TF1("novosibirsk", Novosibirsk, fitMin, fitMax, 3);
// fit->SetParameters(h->GetMaximum(), mean, 0.05); // initial: peak, width, tail
// //  TF1* fit = new TF1("novosibirsk", Novosibirsk,fitMin,fitMax, 4);
// // fit->SetParameters(h->GetMaximum(),mean, 1100, 10); // amp, peak, width, tail

// // fit->SetParameters(3000, 0.06, 1);

// //fit->SetParameters(h->GetBinContent(binLeftSB_min), 0.01, 0.0);
// //fit->FixParameter(2, 0.0);  // default

// //  TF1* fit = new TF1(
// // 		    Form("expFit_%p", h),
// // 		    expDecreasing,
// // 		    fitMin,
// // 		    fitMax,
// // 		    2
// // 		    );

// // // TFitResultPtr fitRes = hSB->Fit(fit, "RQS");

// //     // TF1* fit = new TF1(Form("expFit_%p", h), expDecreasing, h->GetBinCenter(binMin), h->GetBinCenter(binMax), 2);
// //     fit->SetParameters(h->GetBinContent(binMin), 0.001);
//     TFitResultPtr fitRes = h->Fit(fit, "RQMS");  // S = store fit result
//     if (fitRes->Status() != 0) {
//       std::cout << "[WARN] Fit failed with status "
// 		<< fitRes->Status() << std::endl;
//     }

//     if (fitRes.Get() == nullptr || fitRes->IsEmpty()) {
//       result.modelErr = 0.0;
//       return result;
//     }
// bool badFit = false;

// if (fit->GetNDF() <= 0) badFit = true;
// if (fit->GetChisquare() / fit->GetNDF() > 5.0) badFit = true;
// if (!std::isfinite(result.modelErr)) badFit = true;
// if (result.modelErr > 0.5 * result.backgroundYield) badFit = true;

// if (badFit) {
//   std::cout << "[WARN] Rejecting fit for histogram "
//             << h->GetName() << std::endl;
//   result.modelErr = result.backgroundYield; // very conservative
// }

//     TMatrixDSym cov = fitRes->GetCovarianceMatrix();

//     // Step 4: Compute statistics
//     result.statErr = 0.0;
//     result.backgroundYield = h->IntegralAndError(binMin, binMax, result.statErr);
//     result.modelErr = computeModelingUncertainty(fit, cov, h, binMin, binMax);

//     // Step 5: Chi2 / NDF / p-value
//     result.chi2 = fit->GetChisquare();
//     result.ndf  = fit->GetNDF();
//     result.pval = TMath::Prob(result.chi2, result.ndf);

//     // Step 6: Save fitted histogram
//     result.fittedHist = (TH1D*)h->Clone("fittedBkg");
//     result.fittedHist->Reset();
//     for (int ib = binMin; ib <= binMax; ++ib) {
//         double x = h->GetBinCenter(ib);
//         result.fittedHist->SetBinContent(ib, fit->Eval(x));
//         result.fittedHist->SetBinError(ib, 0); // Could store model uncertainty if desired
//     }
//     saveFitPlot(h, fit, fitMin, fitMax,binMin,binMax, 0.6, 0.85, h->GetName());
//     // Step 7: Save to ROOT file
//     // TFile outFile(outputFileName.c_str(), "RECREATE");
//     // h->Write("dataHist");
//     // result.fittedHist->Write("fitHist");
//     // outFile.Close();

//     delete fit; // avoid memory leak

//     return result;
// }
// struct FoMResult {
//   double value;
//   double error;
//   double bkg;
//   double bkg_staterr;
//   double bkg_modelerr;
//   double signal_eff;
//   double total_err;
//   int flag;
// };
struct FoMResult {
    double value;
    double error;
    double bkg;
    double bkg_staterr;
    double bkg_modelerr;
    double signal_eff;
    double total_err;
    int flag;
    std::vector<double> parVals; // New: Passthrough for graphing
    std::vector<double> parErrs; // New: Passthrough for graphing
};
FoMResult errorOnRatio(
    double S,            // signal yield / efficiency
    double S_err,        // uncertainty on signal
    double B,            // background yield
    double statErr,      // statistical error on B (≈ sqrt(B))
    double modelErr,     // modeling uncertainty on B (absolute)
    double baseConstant,  // e.g. 1.5
    double flag
) {
  FoMResult out;

  if (B <= 0.0 || S <= 0.0) {
    //out.valid = false;
    out.value = 0.0;
    out.error = 0.0;
    out.bkg = 0;
    out.bkg_staterr = 0;
    out.bkg_modelerr = 0;
    out.signal_eff = 0;
    out.total_err = 0;
    out.flag = 1;
    return out;
  }

  double sqrtB = std::sqrt(B);

  //  double Z = S / denom;

  // Total background uncertainty
  double sigmaB_tot =
      std::sqrt(statErr * statErr + modelErr * modelErr);
  double denom = baseConstant + sqrtB + sigmaB_tot;
  if (denom <= 0.0) {
    //out.valid = false;                                                                                                                                      
    out.value = 0.0;
    out.error = 0.0;
    return out;
  }

  double Z = S / denom;

  // Partial derivatives
  double dZ_dS = 1.0 / denom;
  double dZ_dB = -0.5 * S / (sqrtB * denom * denom);

  double sigmaZ = std::sqrt(
      std::pow(dZ_dS * S_err, 2) +
      std::pow(dZ_dB * sigmaB_tot, 2)
  );

  out.value = Z;
  out.error = sigmaZ;
  out.bkg = B;
  out.bkg_staterr = statErr;
  out.bkg_modelerr = modelErr;
  out.signal_eff = S;
  out.total_err = sigmaB_tot;
  out.flag = flag;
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
FoMResult computeSignificance(TH1D* hs,TH1D* hb,double mean,double sigma,double integral,string methodSignif,int sigmaRange,char const *tag_name, char const* title, string outpath_dir,int function_switch) {
  double wmin = mean - sigmaRange * sigma;
  double wmax = mean + sigmaRange * sigma;

  int b1s = hs->FindBin(wmin);
  int b2s = hs->FindBin(wmax);
                                                                                                                                                               
    int b1b = hb->FindBin(wmin);                                                                                                                                                                                
    int b2b = hb->FindBin(wmax);  
  // Signal efficiency
    double S_err, B_err;
  double S = hs->IntegralAndError(b1s, b2s,S_err);
  S = S/integral; // S is redefined as Efficiency
  S_err = S_err/integral;
  // -------------------------
  // Background estimate
  // -------------------------scomputeSing
  FitResult FitResults = fitAndSaveBackground(hb,b1b,sigma, mean,sigmaRange,b2b, tag_name, title, outpath_dir,function_switch);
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
  
 double B = hb->IntegralAndError(b1b, b2b, B_err);//FitResults.backgroundYield;
  if(methodSignif.find("true") != string::npos)
    {   S = hs->IntegralAndError(0,hs->GetNbinsX(), S_err)/integral;
      B = hb->IntegralAndError(0,hb->GetNbinsX(),B_err);
    }

 double sigmaB = std::sqrt(FitResults.statErr * FitResults.statErr + FitResults.modelErr * FitResults.modelErr)/B;

  cout << "Background = " << B
       << " " << FitResults.statErr
       << " (stat)"
       << " " << FitResults.modelErr
       << " (model)" << endl;

  cout << "Signal efficiency = " << S << endl;
  
  auto outFOMresults = errorOnRatio(S, S_err,B,FitResults.statErr, FitResults.modelErr, 2.5,FitResults.flag_goodFit);
  if(methodSignif.find("true") != string::npos)
    outFOMresults = errorOnRatio(S, S_err,B,B_err,0, 2.5,FitResults.flag_goodFit);
    outFOMresults.parVals = FitResults.parVals;
    outFOMresults.parErrs = FitResults.parErrs;
    
  // -------------------------
  // Figure of merit
  // -------------------------
  return outFOMresults;//.value, outFOMresults.error;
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
  Resolved_Pt_v1,
  Resolved_Mll,
  Resolved_Minv,
  Resolved_MllVsMinv,
  Boosted_Pt,
  Boosted_Mll,
  Boosted_Minv,
  Boosted_MllVsMinv,
  Boosted_AK8,
  ee_Resolved_Pt,
  ee_Resolved_Pt_v1,
  ee_Resolved_Mll,
  ee_Resolved_Minv,
  ee_Resolved_MllVsMinv,
  ee_Boosted_Pt,
  ee_Boosted_Mll,
  ee_Boosted_Minv,
  ee_Boosted_MllVsMinv,
  ee_Boosted_AK8,
  Resolved_AK4_Mll,
  ee_Resolved_AK4_Mll,
  Boosted_AK8_Mll,
  ee_Boosted_AK8_Mll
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
          "wr_mumu_resolved_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak4jet"   + std::to_string(ak4);

         regions.push_back(r);
      }
    });
  }
  else if  (mode == RegionMode::Resolved_Pt_v1) {
    lepLoop([&](int lep, int sublep) {
      for (int ak4 : ak4jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak4jet_pt     = ak4;

        r.name =
          "wr_mumu_resolved_sr_baseline_leppt" + std::to_string(lep) +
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
  else if (mode == RegionMode::Resolved_AK4_Mll) {
    for (int mll : mll_cuts) {
      for (int ak4 : ak4jet_pts) {
          Region r;
	r.mll  = mll;
	r.ak4jet_pt = ak4;
        r.name =
          "wr_mumu_resolved_sr_baseline_mll" + std::to_string(mll) +
          "_jetpT_" + std::to_string(ak4);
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

  else if (mode == RegionMode::Boosted_AK8_Mll) {
    for (int mll : mll_cuts) {
      for (int ak8 : ak8jet_pts) {
          Region r;
	r.mll  = mll;
	r.ak8jet_pt = ak8;
        r.name =
          "wr_mumu_boosted_sr_baseline_mll" + std::to_string(mll) +
          "_jetpT_" + std::to_string(ak8);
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

  /// --- EE REGIONS ---------- ///
    // ---------------- RESOLVED ----------------
  if (mode == RegionMode::ee_Resolved_Pt) {
    lepLoop([&](int lep, int sublep) {
      for (int ak4 : ak4jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak4jet_pt     = ak4;

        r.name =
          "wr_ee_resolved_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak4jet"   + std::to_string(ak4);

         regions.push_back(r);
      }
    });
  }
  else if  (mode == RegionMode::ee_Resolved_Pt_v1) {
    lepLoop([&](int lep, int sublep) {
      for (int ak4 : ak4jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak4jet_pt     = ak4;

        r.name =
          "wr_ee_resolved_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak4jet"   + std::to_string(ak4);

         regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::ee_Resolved_Mll) {
    lepLoop([&](int lep, int sublep) {
      for (int mll : mll_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.mll           = mll;

        r.name =
          "wr_ee_resolved_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_mll" + std::to_string(mll);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::ee_Resolved_Minv) {
    lepLoop([&](int lep, int sublep) {
      for (int minv : minv_w_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.minv          = minv;

        r.name =
          "wr_ee_resolved_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::ee_Resolved_MllVsMinv) {
    for (int mll : mll_cuts) {
      for (int minv : minv_w_cuts) {
        if (mll > minv) continue;

        Region r;
        r.mll  = mll;
        r.minv = minv;

        r.name =
          "wr_ee_resolved_sr_baseline_mll" + std::to_string(mll) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    }
  }
  else if (mode == RegionMode::ee_Resolved_AK4_Mll) {
    for (int mll : mll_cuts) {
      for (int ak4 : ak4jet_pts) {
          Region r;
	r.mll  = mll;
	r.ak4jet_pt = ak4;
        r.name =
          "wr_ee_resolved_sr_baseline_mll" + std::to_string(mll) +
          "_jetpT_" + std::to_string(ak4);
        regions.push_back(r);
      }
    }
  }

  // ---------------- BOOSTED ----------------
else if (mode == RegionMode::ee_Boosted_Pt) {
    lepLoop([&](int lep, int sublep) {
      for (int ak8 : ak8jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak8jet_pt     = ak8;

        r.name =
          "wr_ee_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak8jet"   + std::to_string(ak8);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::ee_Boosted_Mll) {
    lepLoop([&](int lep, int sublep) {
      for (int mll : mll_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.mll           = mll;

        r.name =
          "wr_ee_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_mll" + std::to_string(mll);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::ee_Boosted_Minv) {
    lepLoop([&](int lep, int sublep) {
      for (int minv : minv_w_cuts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.minv          = minv;

        r.name =
          "wr_ee_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    });
  }

  else if (mode == RegionMode::ee_Boosted_MllVsMinv) {
    for (int mll : mll_cuts) {
      for (int minv : minv_w_cuts) {
	  Region r;
        r.mll  = mll;
        r.minv = minv;

        r.name =
          "wr_ee_boosted_sr_baseline_mll" + std::to_string(mll) +
          "_m_w" + std::to_string(minv);

        regions.push_back(r);
      }
    }
  }

  else if (mode == RegionMode::ee_Boosted_AK8_Mll) {
    for (int mll : mll_cuts) {
      for (int ak8 : ak8jet_pts) {
          Region r;
	r.mll  = mll;
	r.ak8jet_pt = ak8;
        r.name =
          "wr_ee_boosted_sr_baseline_mll" + std::to_string(mll) +
          "_jetpT_" + std::to_string(ak8);
        regions.push_back(r);
      }
    }
  }

  else if (mode == RegionMode::ee_Boosted_Pt) {
    lepLoop([&](int lep, int sublep) {
      for (int ak8 : ak8jet_pts) {
        Region r;
        r.leadlep_pt    = lep;
        r.subleadlep_pt = sublep;
        r.ak8jet_pt     = ak8;

        r.name =
          "wr_ee_boosted_sr_baseline_leppt" + std::to_string(lep) +
          "_subleppt" + std::to_string(sublep) +
          "_ak8jet"   + std::to_string(ak8);

        regions.push_back(r);
      }
    });
  }
  
  else if (mode == RegionMode::ee_Boosted_AK8) {
    for (int lsf : ak8lsf_cuts) {
      for (int msd : ak8msd_cuts) {
        for (int ak8 : ak8jet_pts) {
          Region r;
          r.ak8_lsf  = lsf;
          r.ak8_msd  = msd;
          r.ak8jet_pt = ak8;

          r.name =
            "wr_ee_boosted_sr_baseline_LSF" + std::to_string(lsf) +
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
  Mll_Minv_boosted,
  AK8_Mll_boosted,
  AK4_Mll_resolved,
  ee_LepPt_SublepPt_JetPt,  // 3D
  ee_Mll_resolved,
  ee_Mll_boosted,
  ee_Minv_resolved,
  ee_Minv_boosted,
  ee_AK8,
  ee_Mll_Minv_resolved,
  ee_Mll_Minv_boosted,
  ee_AK8_Mll_boosted,
  ee_AK4_Mll_resolved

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

void Test_oneDPlots_multifile_resolved(string pathname, string regions_str, string variableScan, string gluino_m, string model, string xTitle, string outfilename, double ymaxx, double xmaxx,double yminn,double xminn, string pngname, string methodSignif, int sigmaRange, string mass_info_txtfile, string era, string outpath_fitplots, string input_file_path,int function_switch, string functionType)
{
  ROOT::Math::MinimizerOptions::SetDefaultMaxFunctionCalls(10000);
  ROOT::Math::MinimizerOptions::SetDefaultTolerance(1e-4);

  LoadWRXsec();
  MassInfoReader reader(mass_info_txtfile.c_str());//"gen_wr_ee_resolved_baseline.txt");
  MassInfoReader reader_resolved(mass_info_txtfile.c_str()); //"reco_wr_ee_resolved_baseline.txt");
  MassInfoReader reader_ee("Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt");
  MassInfoReader reader_ee_resolved("Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt");
  char* hname = new char[200];
  sprintf(hname,"optimization_scan_%s_%s_%s_%s.csv",pngname.c_str(),gluino_m.c_str(),variableScan.c_str(), functionType.c_str());
  std::ofstream csvFile(hname);
  csvFile << "RegionName,WR,N,LeadPt,SubleadPt,Minv,Significance,Error,total_bkg,bkg_statErr,bkg_modelErr,Signal_eff,Totalbkg_err,Flag\n";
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
  TString Region_toScan = regions_str.c_str();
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
  std::vector<int> ak8lsf_cuts ={1,2,3,4,5,6,75,85};
  std::vector<int> ak8msd_cuts ={20,30,40,50,60,70,100,150};
  std::vector<int> mll_cuts = {150,200,250,300,350,400,500,600,700,800};
  std::vector<int> minv_w_cuts = {200,400,600,800,1000,1200,1400};
  RegionMode mode;
  
  if (varScanto.Contains("mumu_resolved_mllvsminv"))
    mode = RegionMode::Resolved_MllVsMinv;
  else if (varScanto.Contains("mumu_resolved_mll"))
    mode = RegionMode::Resolved_Mll;
  else if (varScanto.Contains("mumu_resolved_minv"))
    mode = RegionMode::Resolved_Minv;
  else if (varScanto.Contains("mumu_resolved"))
    mode = RegionMode::Resolved_Pt;
  else   if (varScanto.Contains("mumu_boosted_mllvsminv"))
    mode = RegionMode::Boosted_MllVsMinv;
  else if (varScanto.Contains("mumu_boosted_mll"))
    mode = RegionMode::Boosted_Mll;
  else if (varScanto.Contains("mumu_boosted_minv"))
    mode = RegionMode::Boosted_Minv;
  else if (varScanto.Contains("mumu_boosted_ak8"))
    {
    mode = RegionMode::Boosted_AK8;
    }
  else if (varScanto.Contains("mumu_boosted_ak8svsMll"))
    {
    mode = RegionMode::Boosted_AK8_Mll;
    }
  else if (varScanto.Contains("resolved_ak4svsMll"))
    {
    mode = RegionMode::Resolved_AK4_Mll;
    }

  else if(varScanto.Contains("mumu_boosted"))
    mode = RegionMode::Boosted_Pt;

  // ee regions
  else if (varScanto.Contains("ee_resolved_mllvsminv"))
    mode = RegionMode::ee_Resolved_MllVsMinv;
  else if (varScanto.Contains("ee_resolved_mll"))
    mode = RegionMode::ee_Resolved_Mll;
  else if (varScanto.Contains("ee_resolved_minv"))
    mode = RegionMode::ee_Resolved_Minv;
  else if (varScanto.Contains("ee_resolved"))
    mode = RegionMode::ee_Resolved_Pt;
  else if (varScanto.Contains("ee_resolved_4000"))
    mode = RegionMode::ee_Resolved_Pt_v1;
  else   if (varScanto.Contains("ee_boosted_mllvsminv"))
    mode = RegionMode::ee_Boosted_MllVsMinv;
  else if (varScanto.Contains("ee_boosted_mll"))
    mode = RegionMode::ee_Boosted_Mll;
  else if (varScanto.Contains("ee_boosted_minv"))
    mode = RegionMode::ee_Boosted_Minv;
  else if (varScanto.Contains("ee_boosted_ak8"))
    {
    mode = RegionMode::ee_Boosted_AK8;
    }
   else if (varScanto.Contains("ee_boosted_ak8svsMll"))
    {
    mode = RegionMode::ee_Boosted_AK8_Mll;
    }
  else if (varScanto.Contains("ee_resolved_ak4svsMll"))
    {
    mode = RegionMode::ee_Resolved_AK4_Mll;
    }
  else    
    mode = RegionMode::ee_Boosted_Pt;
  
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

ScanConfig scan_boosted_ak8_mll {
  ScanType::AK8_Mll_boosted,
  "Significance scan",
  &mll_cuts,
  &ak8jet_pts,
  nullptr,
  "m_{ll} [GeV]",
  "AK8 jet p_{T} [GeV]",
  ""
};
 ScanConfig scan_resolved_ak4_mll {
   ScanType::AK4_Mll_resolved,
  "Significance scan",
  &mll_cuts,
  &ak4jet_pts,
  nullptr,
  "m_{ll} [GeV]",
  "AK4 jet p_{T} [GeV]",
  ""
};

 // EE regions - scan configuration
 ScanConfig ee_scan_boosted_pt {
  ScanType::ee_LepPt_SublepPt_JetPt,
  "Significance scan",
  &leadlep_pts,
  &subleadlep_pts,
  &ak8jet_pts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "AK8 jet p_{T} [GeV]"
};

ScanConfig ee_scan_resolved_pt {
  ScanType::ee_LepPt_SublepPt_JetPt,
  "Significance scan",
  &leadlep_pts,
  &subleadlep_pts,
  &ak4jet_pts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "AK4 jet p_{T} [GeV]"
};

ScanConfig ee_scan_resolved_mll {
  ScanType::ee_Mll_resolved,
  "Significance scan",
  &leadlep_pts,
  &subleadlep_pts,
  &mll_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{ll} [GeV]",
};
ScanConfig ee_scan_boosted_mll {
  ScanType::ee_Mll_boosted,
  "Significance scan",
   &leadlep_pts,
  &subleadlep_pts,
  &mll_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{ll} [GeV]",
};

ScanConfig ee_scan_resolved_minv {
  ScanType::ee_Minv_resolved,
  "Significance scan",
   &leadlep_pts,
  &subleadlep_pts,
  &minv_w_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{lljj} [GeV]",
};
ScanConfig ee_scan_boosted_minv {
  ScanType::ee_Minv_boosted,
  "Significance scan",
   &leadlep_pts,
  &subleadlep_pts,
  &minv_w_cuts,
  "Lead lepton p_{T} [GeV]",
  "Sublead lepton p_{T} [GeV]",
  "m_{lJ} [GeV]",
};

ScanConfig ee_scan_boosted_ak8 {
  ScanType::ee_AK8,
  "Significance scan",
  &ak8jet_pts,
  &ak8lsf_cuts,
  &ak8msd_cuts,
  "AK8 p_{T} [GeV]",
  "AK8 LSF",
  "AK8 msd [GeV]",
};


ScanConfig ee_scan_resolved_mll_minv {
  ScanType::ee_Mll_Minv_resolved,
  "Significance scan",
  &mll_cuts,
  &minv_w_cuts,
  nullptr,
  "m_{ll} [GeV]",
  "m_{lljj} [GeV]",
  ""
};
 ScanConfig ee_scan_boosted_mll_minv {
  ScanType::ee_Mll_Minv_boosted,
  "Significance scan",
  &mll_cuts,
  &minv_w_cuts,
  nullptr,
  "m_{ll} [GeV]",
  "m_{lJ} [GeV]",
  ""
};

 ScanConfig ee_scan_boosted_ak8_mll {
  ScanType::ee_AK8_Mll_boosted,
  "Significance scan",
  &mll_cuts,
  &ak8jet_pts,
  nullptr,
  "m_{ll} [GeV]",
  "AK8 jet p_{T} [GeV]",
  ""
};
 ScanConfig ee_scan_resolved_ak4_mll {
   ScanType::ee_AK4_Mll_resolved,
  "Significance scan",
  &mll_cuts,
  &ak4jet_pts,
  nullptr,
  "m_{ll} [GeV]",
  "AK4 jet p_{T} [GeV]",
  ""
};


// ================================
// 4. Choose scan based on region mode
// ================================

ScanConfig* scanCfg = nullptr;

 if (mode == RegionMode::Boosted_Pt)
   scanCfg = &scan_boosted_pt;
 else if ((mode == RegionMode::Resolved_Pt)||(mode == RegionMode::Resolved_Pt_v1))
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
 else if (mode == RegionMode::Boosted_AK8_Mll)
   scanCfg = &scan_boosted_ak8_mll;
 else if (mode == RegionMode::Resolved_AK4_Mll)
   scanCfg = &scan_resolved_ak4_mll;

 // for ELECTRONS


 if (mode == RegionMode::ee_Boosted_Pt)
   scanCfg = &ee_scan_boosted_pt;
 else if ((mode == RegionMode::ee_Resolved_Pt)||(mode == RegionMode::ee_Resolved_Pt_v1))
   scanCfg = &ee_scan_resolved_pt;
 else if (mode == RegionMode::ee_Resolved_MllVsMinv)
   scanCfg = &ee_scan_resolved_mll_minv;
 else if (mode == RegionMode::ee_Boosted_MllVsMinv)
   scanCfg = &ee_scan_boosted_mll_minv;
 else if (mode == RegionMode::ee_Resolved_Mll)
    scanCfg = &ee_scan_resolved_mll;
 else if (mode == RegionMode::ee_Boosted_Mll)
   scanCfg = &ee_scan_boosted_mll;
 else if (mode == RegionMode::ee_Boosted_AK8)
   scanCfg = &ee_scan_boosted_ak8;
 else if (mode == RegionMode::ee_Resolved_Minv)
    scanCfg = &ee_scan_resolved_minv;
 else if (mode == RegionMode::ee_Boosted_Minv)
   scanCfg = &ee_scan_boosted_minv;
 else if (mode == RegionMode::ee_Boosted_AK8_Mll)
   scanCfg = &ee_scan_boosted_ak8_mll;
 else if (mode == RegionMode::ee_Resolved_AK4_Mll)
   scanCfg = &ee_scan_resolved_ak4_mll;


 //  ------------------------- printing Configuration  ----- ///
 cout << "Printing the configuration "<<endl;
 cout<<"Regions to scan : "<< regions_str.c_str()<<endl;
 cout<<"Set of Variables to Scan : "<< variableScan.c_str()<<endl;
 cout<<"Region Mode : "<< regions[0].name.c_str()<<endl;
 cout<< "Scan Config : "<< scanCfg->title.c_str() <<endl;
 cout<< "Gluino Mass : "<<gluino_m.c_str()<<endl;
 cout<< "Out put filename : "<<outfilename.c_str()<<endl;
 cout<< "Which method to choose :"<< methodSignif.c_str()<<endl;
 cout <<" sigma range around the peak : "<<sigmaRange<<endl;
 cout<< "mass, integral, sigma, mean from the file : "<<mass_info_txtfile.c_str()<<endl;
 cout<<"ERA for signals to be analyzer : "<<era.c_str()<<endl;
 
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
  MassInfo m_ee[7];
  MassInfo m_ee_resolved[7];

  f1[0] = new TFile("WRAnalyzer_allbkg.root");
  std::vector<TH3D*> h3_histograms;
  std::vector<TH2D*> h2_histograms;
  int M_G;
  std::vector<int> M_N ;

  if (Model.Contains("WR")) {
  int current_WR = -1;
  std::vector<int> wr_masses = {1800, 2000, 2400, 2800, 3000, 3200, 3600, 4000, 4400, 6000, 8000};
  
  // Dynamically extract the WR mass from the string
  for (int wr : wr_masses) {
    if (Gluino_m.Contains(std::to_string(wr).c_str())) {
      current_WR = wr;
      break;
    }
  }

  if (current_WR != -1) {
    bool isResolved = Region_toScan.Contains("resolved");
    std::vector<int> target_N;

    // Map the N masses based on the WR mass and topological region
    if (current_WR == 1800)      target_N = isResolved ? std::vector<int>{1000, 1200, 1400, 1600} : std::vector<int>{100,200, 400, 600};
    else if (current_WR == 2000) target_N = isResolved ? std::vector<int>{600, 1000, 1400, 1600, 1800} : std::vector<int>{100, 200, 400,600};
    else if (current_WR == 2400) target_N = isResolved ? std::vector<int>{1200, 1600, 2000, 2300} : std::vector<int>{100, 200, 600, 800};
    else if (current_WR == 2800) target_N = isResolved ? std::vector<int>{1400, 2000, 2200, 2600} : std::vector<int>{100, 200, 400, 800};
    else if (current_WR == 3000) target_N = isResolved ? std::vector<int>{1600, 2200, 2400, 2800} : std::vector<int>{200, 400, 600, 1000};
    else if (current_WR == 3200) target_N = isResolved ? std::vector<int>{1600, 2400, 2600, 2800} : std::vector<int>{200, 400, 600, 1000};
    else if (current_WR == 3600) target_N = isResolved ? std::vector<int>{1800, 2600, 3000, 3200} : std::vector<int>{200, 400, 800, 1200};
    else if (current_WR == 4000) target_N = isResolved ? std::vector<int>{2000, 2800, 3200, 3600} : std::vector<int>{200, 400, 1000, 2000};
    else if (current_WR == 4400) target_N = isResolved ? std::vector<int>{2200, 3000, 3600, 4000} : std::vector<int>{100, 400, 1400, 2200};
    else if (current_WR == 6000) target_N = isResolved ? std::vector<int>{3200, 4200, 5200, 5900} : std::vector<int>{100, 200, 600, 3000};
    else if (current_WR == 8000) target_N = isResolved ? std::vector<int>{4000, 5600, 6400, 7200} : std::vector<int>{800, 1600, 2400, 4000};
    // Set global and fixed variables
    M_G = current_WR;
    M_N = target_N; // Vector assignment
    n_files = target_N.size();
    legend_title = {Form("M_{W} = %d", current_WR)};
    f1[0] = new TFile("WRAnalyzer_allbkg.root");

    Nlsp_m.clear();
    legend_texts_v1.clear();

    // Dynamically load files, cross-sections, and events
    for (size_t i = 0; i < target_N.size(); ++i) {
      int n_mass = target_N[i];
      
      Nlsp_m.push_back(std::to_string(n_mass));
      legend_texts_v1.push_back(Form("M_{N} = %d GeV", n_mass));

      TString filename = Form("%s/WRAnalyzer_signal_WR%d_N%d.root",input_file_path.c_str(), current_WR, n_mass);
      f[i] = new TFile(filename);

      double xs = GetXsec(current_WR, n_mass);
      total_sigEvents[i] = xs * 59.58 * 1000;

      m[i] = reader.get(current_WR, n_mass);
      m_resolved[i] = reader_resolved.get(current_WR, n_mass);
      m_ee[i] = reader_ee.get(current_WR, n_mass);
      m_ee_resolved[i] = reader_ee_resolved.get(current_WR, n_mass);
      m[i].integral = m[i].integral + m_ee[i].integral;
      cout<<"started integral "<<m[i].integral<<"\t"<<m_resolved[i].integral<<"\t"<<m_ee[i].integral<<"\t"<<m_ee_resolved[i].integral<<"\t"<<n_mass<<endl;
    }

    // Dynamic Histogram Generation (exactly as you wrote it)
    std::vector<std::string> WR_m = {std::to_string(current_WR)};
    for (size_t i = 0; i < Nlsp_m.size(); ++i) {
      if ((scanCfg->type == ScanType::Mll_Minv_resolved) || (scanCfg->type == ScanType::Mll_Minv_boosted) || (scanCfg->type == ScanType::AK4_Mll_resolved) || (scanCfg->type == ScanType::AK8_Mll_boosted)) {
        TH2D* h2 = new TH2D(
          Form("h2_sig_%zu", i), scanCfg->title.c_str(),
          scanCfg->xvals->size(), 0.5, scanCfg->xvals->size() + 0.5,
          scanCfg->yvals->size(), 0.5, scanCfg->yvals->size() + 0.5
        );
        for (size_t ix = 0; ix < scanCfg->xvals->size(); ++ix) h2->GetXaxis()->SetBinLabel(ix + 1, std::to_string(scanCfg->xvals->at(ix)).c_str());
        for (size_t iy = 0; iy < scanCfg->yvals->size(); ++iy) h2->GetYaxis()->SetBinLabel(iy + 1, std::to_string(scanCfg->yvals->at(iy)).c_str());
        h2_histograms.push_back(h2);
      } else {
        TH3D* h3 = new TH3D(
          Form("h3_sig_%zu", i), scanCfg->title.c_str(),
          scanCfg->xvals->size(), 0.5, scanCfg->xvals->size() + 0.5,
          scanCfg->yvals->size(), 0.5, scanCfg->yvals->size() + 0.5,
          scanCfg->zvals->size(), 0.5, scanCfg->zvals->size() + 0.5
        );
        for (size_t ix = 0; ix < scanCfg->xvals->size(); ++ix) h3->GetXaxis()->SetBinLabel(ix + 1, std::to_string(scanCfg->xvals->at(ix)).c_str());
        for (size_t iy = 0; iy < scanCfg->yvals->size(); ++iy) h3->GetYaxis()->SetBinLabel(iy + 1, std::to_string(scanCfg->yvals->at(iy)).c_str());
        for (size_t iz = 0; iz < scanCfg->zvals->size(); ++iz) h3->GetZaxis()->SetBinLabel(iz + 1, std::to_string(scanCfg->zvals->at(iz)).c_str());
        h3_histograms.push_back(h3);
      }
    }
  }
  }


    int  i = 1; 
    int  n_var = varName.size();
    int n_cut = baseline.size();
    int n_final = i+n_files;
    int n_start=0;
    TGraphErrors* gr_significance[10];
    TGraphErrors* gr_bkgYield[10];
    TGraphErrors* gr_bkgModelError[10];
    TGraphErrors* gr_bkgError[10];
    TGraphErrors* gr_bkgFitfail[10];
    TGraphErrors* gr_sigEff[10];
TGraphErrors* gr_par0[10]; // Normalization
TGraphErrors* gr_par1[10]; // Power / Slope
 TGraphErrors* gr_par2[10];
 TGraphErrors* gr_par3[10];
    // for (int i = 0; i < 10; i++){      
    //   gr_significance[i] = new TGraphErrors();
    //   gr_bkgYield[i] = new TGraphErrors();
    //   gr_bkgModelError[i] = new TGraphErrors();
    //   gr_bkgError[i] = new TGraphErrors();
    //   gr_bkgFitfail[i] = new TGraphErrors();
    //   gr_sigEff[i] = new TGraphErrors();
    // }
    for (int i = 0; i < n_final; i++) {

      gr_significance[i] = new TGraphErrors();
      gr_significance[i]->SetName(Form("gr_significance_%d", i));
      gr_significance[i]->SetTitle(Form("Significance;Cut index;Significance"));
      gr_bkgYield[i] = new TGraphErrors();
      gr_bkgYield[i]->SetName(Form("gr_bkgYield_%d", i));
      gr_bkgYield[i]->SetTitle(Form("Background Yield;Cut index;Yield"));
      
      gr_bkgModelError[i] = new TGraphErrors();
      gr_bkgModelError[i]->SetName(Form("gr_bkgModelError_%d", i));
      gr_bkgModelError[i]->SetTitle(Form("Background Model Error;Cut index;Error"));
      
      gr_bkgError[i] = new TGraphErrors();
      gr_bkgError[i]->SetName(Form("gr_bkgError_%d", i));
      gr_bkgError[i]->SetTitle(Form("Total Background Error;Cut index;Error"));
      
      gr_bkgFitfail[i] = new TGraphErrors();
      gr_bkgFitfail[i]->SetName(Form("gr_bkgFitfail_%d", i));
      gr_bkgFitfail[i]->SetTitle(Form("Background Fit Flag;Cut index;Flag"));
      
      gr_sigEff[i] = new TGraphErrors();
      gr_sigEff[i]->SetName(Form("gr_sigEff_%d", i));
      gr_sigEff[i]->SetTitle(Form("Signal Efficiency;Cut index;Efficiency"));
      gr_par0[i] = new TGraphErrors();
    gr_par0[i]->SetName(Form("gr_par0_%d", i));
    gr_par0[i]->SetTitle("Fit Parameter 0 (Norm);Cut index;Parameter 0");
    
    gr_par1[i] = new TGraphErrors();
    gr_par1[i]->SetName(Form("gr_par1_%d", i));
    gr_par1[i]->SetTitle("Fit Parameter 1 (Slope/Power);Cut index;Parameter 1");
    gr_par2[i] = new TGraphErrors();
    gr_par2[i]->SetName(Form("gr_par2_%d", i));
    gr_par2[i]->SetTitle("Fit Parameter 2 (Slope/Power);Cut index;Parameter 2");
    gr_par3[i] = new TGraphErrors();
    gr_par3[i]->SetName(Form("gr_par3_%d", i));
    gr_par3[i]->SetTitle("Fit Parameter 3 (Slope/Power);Cut index;Parameter 3");


    }
    std::string region;
    //    for(int ir =0; ir<regions_baseline.size(); ir++){
    int i_r=0;
    vector<TGraphErrors*> hist_list_Bjets;
    vector<TGraphErrors*> hist_list_bkgY;
    vector<TGraphErrors*> hist_list_bkgModelErr;
    vector<TGraphErrors*> hist_list_bkgErr;
    vector<TGraphErrors*> hist_list_bkgFitfail;
    vector<TGraphErrors*> hist_list_signalEff;
    vector<TGraphErrors*> hist_list_par0;
vector<TGraphErrors*> hist_list_par1;
 vector<TGraphErrors*> hist_list_par2;
vector<TGraphErrors*> hist_list_par3;

    std::string to_remove = "wr_mumu_boosted_sr_baseline";
    std::string s_copy;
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
      //      if(i_r>10) continue;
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
	       std::string histStr = hist_name;
	       std::string regionName = r.name;
	       if(i_file<1){
		 cout<<hist_name<<"\t"<<f1[i_file]->GetName()<<"\t"<<rebin[i_var]<<"\t"<<xmin[i_var]<<"\t"<<xmax[i_var]<<"\t"<<i_var<<endl;
		 Td_hist = (TDirectory*)f1[i_file]->Get(r.name.c_str());
		 h_resp = (TH1D*)Td_hist->Get(hist_name);
		 size_t pos = histStr.find("mumu");
		 cout<<histStr.c_str()<<"\t"<<regionName.c_str()<<"ME"<<endl;
		 histStr.replace(pos, 4, "ee");
		 pos = regionName.find("mumu");
		 regionName.replace(pos, 4, "ee");
		 cout<<histStr.c_str()<<"\t"<<regionName.c_str()<<"ME"<<endl;
		 Td_hist = (TDirectory*)f1[i_file]->Get(regionName.c_str());
		 TH1D* h_resp2 = (TH1D*)Td_hist->Get(histStr.c_str());
		 h_resp->Add(h_resp2);
		 //cout<<"signal samples"<<"\t"<<h_resp<<"\t"<<i_file<<endl;
	       }
	       else
		 {
		   // if(i_file-1 == 0) {
		   cout<<"onsdie  "<<hist_name<<"\t"<<f[i_file-1]->GetName()<<"\t"<<i_var<<"\t"<<i_file<<"\t"<<r.name.c_str()<<"\t"<<f[i_file-1]->GetName()<<"\t"<<endl;
		   //continue;}
		   //if(Gluino_m.Contains("4000")){
		     // if(!(regions_str.find("boosted") != string::npos)){
		     // size_t pos = histStr.find("boosted");
		     // if (pos != std::string::npos)
		     //   histStr.replace(pos, 7, "resolved");
		     // pos = regionName.find("boosted");
		     // if (pos != std::string::npos)
		     //   regionName.replace(pos, 7, "resolved");
		     // }
		     //}
		   //cout<<regionName.c_str()<<"\t"<<histStr.c_str()<<endl;
		   Td_hist = (TDirectory*)f[i_file-1]->Get(r.name.c_str());//egionName.c_str());
		   h_resp = (TH1D*)Td_hist->Get(hist_name);//Str.c_str());
		   size_t pos = histStr.find("mumu");
                 histStr.replace(pos, 4, "ee");
                 pos = regionName.find("mumu");
                 regionName.replace(pos, 4, "ee");
		 cout<<histStr.c_str()<<"\t"<<regionName.c_str()<<"\t"<<"ME"<<endl;
                 Td_hist = (TDirectory*)f[i_file-1]->Get(regionName.c_str());
                 TH1D* h_resp2 = (TH1D*)Td_hist->Get(histStr.c_str());
                 h_resp->Add(h_resp2);
		 
		   // if(era.find("Run2") != string::npos)
		   //   h_resp->Scale(109.95/59.83);
		   // if (i_r==1)
		   //   {
                   //   m_resolved[i_file-1].integral =	h_resp->Integral()*59.74*1000;
		   //   //		     cout<<m_resolved[i_file-1].integral<<"\t"<<"m_resolved updated integral()"<<endl;
		   //   }
		 }
	       ////cout<<"resp "<<h_resp->Integral()<<"\t"<<rebin[i_var]<<"\t"<<xmin[i_var]<<"\t"<<xmax[i_var]<<endl;
	       //	       h_resp= setMyRange(h_resp,xmin[i_var],xmax[i_var]+0.01*xmax[i_var]);
	       setLastBinAsOverFlow(h_resp);
	       //	       h_resp->Rebin(2);
	       // if(rebin[i_var]!=1){
               //   h_resp->Rebin(rebin[i_var]);
               // }
	       //h_resp= setMyRange(h_resp,xmin[i_var],xmax[i_var]+0.01*xmax[i_var]);
	       
	       //h_resp->Scale(59.74*1000);
	        if((regions_str.find("boosted") != string::npos))
		  h_resp->GetXaxis()->SetTitle("M_{lJ}");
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
	     s_copy = r.name;
	     // int inter = m[n-1].integral;
	     // m[n-1].integral = inter + m_ee[n-1].integral;
	     // cout<<"updated integral  "<<"\t"<< m[n-1].integral <<"\t"<<inter<<"\t"<<m_ee[n-1].integral<<endl;
	       
	     if(!(regions_str.find("boosted") != string::npos))
	       {
		 // double intee =  m[n-1].integral; 
		 // m[n-1] = m_resolved[n-1];
		 // m_ee[n-1] = m_ee_resolved[n-1];
		 // inter = m_resolved[n-1].integral;
		 // m[n-1].integral = inter + m_ee_resolved[n-1].integral;
		 //m[n-1].integral = intee;
		 to_remove = "wr_mumu_boosted_sr_baseline";
		 cout<<"UPDATING integral for resolved"<<endl;
		 size_t pos = s_copy.find(to_remove);
		 if (pos != std::string::npos) {
		   s_copy.erase(pos, to_remove.length());  // remove substring
		 }
	       }
	     double Signif, Signif_err,bkg, bkg_staterr,bkg_modelerr,signal_eff,total_err;
	     sprintf(full_path,"%s_%s_%s_%s",model.c_str(),gluino_m.c_str(),Nlsp_m[n-1].c_str(),variableScan.c_str());//,pngname.c_str(),methodSignif.c_str());
	     
	     sprintf(full_path1,"%s_WR%s_N%s_%s",regions_str.c_str(),gluino_m.c_str(),Nlsp_m[n-1].c_str(),s_copy.c_str());
	     sprintf(full_path2, "%s/%s/WR%d_N%d",pathname.c_str(),outpath_fitplots.c_str(),M_G,M_N[n-1]);
	     string out_path = full_path2;
	     
	     fs::path dir_path = out_path; //"example_folder/sub_folder";
	     // Check if the path already exists
	     if (!fs::exists(dir_path)) {
	       std::cout << "Path does not exist. Creating directory..." << dir_path<< std::endl;
	       // create_directories creates the folder and any missing parent folders
	       if (fs::create_directories(dir_path))
		 std::cout << "Directory created successfully!" << dir_path << std::endl;
	       else 
		 std::cerr << "Failed to create directory." << std::endl;
	       
	     }
	     else
	       std::cout << "The directory already exists." << dir_path<<std::endl;
	     
	     FoMResult outFOMresults = computeSignificance(hS, h_BGSum,m[n-1].mean, m[n-1].sigma, m[n-1].integral, methodSignif,sigmaRange, full_path, full_path1, out_path,function_switch);
	     Signif = outFOMresults.value;
	     Signif_err = outFOMresults.error;	     
	     int luv = 10000 * r.leadlep_pt + 1000 * r.subleadlep_pt + r.ak8jet_pt;
	     cout<<"yes "<<i_r<<"\t"<<Signif<<"\t"<<Signif_err<<"\t"<<n<<"\t"<<r.leadlep_pt<<"\t"<<r.subleadlep_pt<<"\t"<<r.ak8jet_pt<<"\t"<<"\t"<<hS->Integral()<<"\t"<<h_BGSum->Integral()<<"\t"<<m[n-1].mean<<"\t"<<m[n-1].sigma<<"\t"<<m[n-1].integral<<"\t"<<m_ee[n-1].integral<<endl;
	     cout<<"Sign Eff"<<"\t"<<outFOMresults.signal_eff<<"\t"<<i_r<<endl;
	     //if(outFOMresults.flag !=1) continue;
	     gr_bkgFitfail[n-1]->SetPoint(gr_bkgFitfail[n-1]->GetN(), (double)i_r, outFOMresults.flag);
	     if (outFOMresults.flag != 1) {
	       cout << "Skipping graph points for region " << i_r << " due to bad fit flag: " << outFOMresults.flag << endl;
	       //continue; // This skips the SetPoints below AND the CSV/3D histogram logic
	     }
	     int nextPt = gr_significance[n-1]->GetN();
	     gr_significance[n-1]->SetPoint(nextPt, (double)i_r, Signif);
	     gr_bkgYield[n-1]->SetPoint(nextPt, (double)i_r, outFOMresults.bkg);
	     double relModelErr = (outFOMresults.bkg > 0) ? outFOMresults.bkg_modelerr/outFOMresults.bkg : 0;
         double relTotalErr = (outFOMresults.bkg > 0) ? outFOMresults.total_err/outFOMresults.bkg : 0;
	 gr_bkgModelError[n-1]->SetPoint(nextPt, (double)i_r, relModelErr);
         gr_bkgError[n-1]->SetPoint(nextPt, (double)i_r, relTotalErr);
         gr_sigEff[n-1]->SetPoint(nextPt, (double)i_r, outFOMresults.signal_eff);
	 if (outFOMresults.parVals.size() > 1) {
	   gr_par0[n-1]->SetPoint(nextPt, (double)i_r, outFOMresults.parVals[0]);
	   gr_par0[n-1]->SetPointError(nextPt, 0, outFOMresults.parErrs[0]); // or x-error if you have one
	   
	   gr_par1[n-1]->SetPoint(nextPt, (double)i_r, outFOMresults.parVals[1]);
	   gr_par1[n-1]->SetPointError(nextPt, 0, outFOMresults.parErrs[1]);
	   if(outFOMresults.parVals.size() > 2){
	     gr_par2[n-1]->SetPoint(nextPt, (double)i_r, outFOMresults.parVals[2]);
	     gr_par2[n-1]->SetPointError(nextPt, 0, outFOMresults.parErrs[2]);
	     if(outFOMresults.parVals.size() > 3){
	     gr_par3[n-1]->SetPoint(nextPt, (double)i_r, outFOMresults.parVals[3]);
	     gr_par3[n-1]->SetPointError(nextPt, 0, outFOMresults.parErrs[3]);
	     }
	   }
	 }

	     // gr_significance[n-1]->SetPoint(i_r,  i_r, Signif);
	     // //	     gr_significance[n-1]->SetPointError(i_r,0,Signif_err);
	     // //gr_bkgFitfail[n-1]->SetPoint(i_r,  i_r, outFOMresults.flag);
	     // gr_bkgYield[n-1]->SetPoint(i_r,i_r,outFOMresults.bkg);
	     // gr_bkgModelError[n-1]->SetPoint(i_r,i_r,outFOMresults.bkg_modelerr/outFOMresults.bkg);
	     // gr_bkgError[n-1]->SetPoint(i_r,i_r,outFOMresults.total_err/outFOMresults.bkg);
	     // gr_sigEff[n-1]->SetPoint(i_r,i_r,outFOMresults.signal_eff);
	     // if(outFOMresults.flag !=1) continue;
	     int xbin = -1, ybin = -1, zbin = -1;
	     //cout<<"\t"<<"scan type"<<endl;
	     if (scanCfg->type == ScanType::LepPt_SublepPt_JetPt) {

	       xbin = findBin(*scanCfg->xvals, r.leadlep_pt);
	       ybin = findBin(*scanCfg->yvals, r.subleadlep_pt);
	       //cout<< "inside CSV file filling step "<<endl;
	       int jetpt = (scanCfg == &scan_resolved_pt) ? r.ak4jet_pt : r.ak8jet_pt;
	       //cout<< "inside CSV file filling step "<<endl;  
	       zbin = findBin(*scanCfg->zvals, jetpt);
	       //cout<< "inside CSV file filling step "<<endl;  
	       csvFile << r.name << ","
		       << M_G<<","
		       << M_N[n-1]<<","
		       << r.leadlep_pt << ","
		       << r.subleadlep_pt << ","
		       << jetpt << ","   
		       << std::fixed << std::setprecision(4) << Signif <<","
		       << std::fixed << std::setprecision(4) << Signif_err <<","
		       << outFOMresults.bkg <<","
		       << outFOMresults.bkg_staterr <<","
		       << outFOMresults.bkg_modelerr <<","
		       << outFOMresults.signal_eff <<","
		       << outFOMresults.total_err << ","
		       << outFOMresults.flag <<    "\n";
	       //cout<< "filled csv file "<<endl;  
	       if (xbin > 0 && ybin > 0 && zbin > 0) {
		 h3_histograms.at(n - 1)->SetBinContent(xbin, ybin, zbin, Signif);
		 h3_histograms.at(n - 1)->SetContour(50);
		 //cout<<"filling 3D and 2 D histograms"<<endl;
	       }
	     }
	     else if ((scanCfg->type == ScanType::Mll_resolved)||(scanCfg->type == ScanType::Mll_boosted)) {
	       xbin = findBin(*scanCfg->xvals, r.leadlep_pt);
	       ybin = findBin(*scanCfg->yvals, r.subleadlep_pt);
	       int jetpt = (scanCfg == &scan_resolved_pt) ? r.ak4jet_pt : r.ak8jet_pt;
	       zbin = findBin(*scanCfg->zvals, r.mll);
	       csvFile << r.name << ","
		       << M_G<<","
                       <<M_N[n-1]<<","
                       << r.leadlep_pt << ","
                       << r.subleadlep_pt << ","
                       << r.mll << ","
                       << std::fixed << std::setprecision(4) << Signif<<","
		       << std::fixed << std::setprecision(4) << Signif_err <<","
		       << outFOMresults.bkg <<","
                       << outFOMresults.bkg_staterr <<","
                       << outFOMresults.bkg_modelerr <<","
                       << outFOMresults.signal_eff <<","
                       << outFOMresults.total_err <<","
                       << outFOMresults.flag <<  "\n";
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
		       << M_G<<","
		       << M_N[n-1]<<","
                       << r.subleadlep_pt << ","
                       << r.minv << ","
			<< std::fixed << std::setprecision(4) << Signif<<","
		       << std::fixed << std::setprecision(4) << Signif_err <<","
		       << outFOMresults.bkg <<","
                       << outFOMresults.bkg_staterr <<","
                       << outFOMresults.bkg_modelerr <<","
                       << outFOMresults.signal_eff <<","
                       << outFOMresults.total_err <<","
                       << outFOMresults.flag << "\n";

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
		       << M_G<<","
                       << M_N[n-1]<<","
                       << r.ak8jet_pt << ","
                       << r.ak8_lsf << ","
                       << r.ak8_msd << ","
		       << std::fixed << std::setprecision(4) << Signif<<","
                       << std::fixed << std::setprecision(4) << Signif_err <<","
		       << outFOMresults.bkg <<","
                       << outFOMresults.bkg_staterr <<","
                       << outFOMresults.bkg_modelerr <<","
                       << outFOMresults.signal_eff <<","
		       << outFOMresults.total_err <<","
                       << outFOMresults.flag << "\n";
	       if (xbin > 0 && ybin > 0 && zbin > 0) {
		 h3_histograms.at(n - 1)->SetBinContent(xbin, ybin, zbin, Signif);
		 h3_histograms.at(n - 1)->SetContour(50);
	       }
             }

	     else if ((scanCfg->type == ScanType::Mll_Minv_resolved) ||(scanCfg->type == ScanType::Mll_Minv_boosted)|| (scanCfg->type == ScanType::AK4_Mll_resolved) || (scanCfg->type == ScanType::AK8_Mll_boosted)) {
	       //cout<<" I am in Mll Minv tool "<<endl;
	       xbin = findBin(*scanCfg->xvals, r.mll);
	       ybin = findBin(*scanCfg->yvals, r.minv);
	       h2_histograms.at(n - 1)->SetBinContent(xbin, ybin, Signif);//}
	           csvFile << r.name << ","
                       << M_G<<","
                       << M_N[n-1]<<","
                       << r.mll << ","
                       << r.ak4jet_pt << ","
                       << r.ak4jet_pt << ","
                       << std::fixed << std::setprecision(4) << Signif<<","
                       << std::fixed << std::setprecision(4) << Signif_err <<","
                       << outFOMresults.bkg <<","
                       << outFOMresults.bkg_staterr <<","
                       << outFOMresults.bkg_modelerr <<","
                       << outFOMresults.signal_eff <<","
                       << outFOMresults.total_err <<","
                       << outFOMresults.flag << "\n";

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
//    cout<<" I have come till here "<<endl; 
 TFile* neww = new TFile(outfilename.c_str(),"RECREATE");
 neww->cd();
 if(h3_histograms.size()!=0){
 for (int ij=0;ij<n_files;ij++)
   h3_histograms.at(ij)->Write();
 }
 if(h2_histograms.size()!=0){
   for (int ij=0;ij<n_files;ij++)
   h2_histograms.at(ij)->Write();
 }
 for (int ij=0;ij<n_files; ij++){
   gr_significance[ij]->Write();//SetPoint(i_r,  i_r, Signif);
   gr_bkgFitfail[ij]->Write();//SetPoint(i_r,  i_r, outFOMresults.flag);
   gr_bkgYield[ij]->Write();//SetPoint(i_r,i_r,outFOMresults.bkg);
   gr_bkgModelError[ij]->Write();//SetPoint(i_r,i_r,outFOMresults.bkg_modelerr);
   gr_bkgError[ij]->Write();//SetPoint(i_r,i_r,outFOMresults.total_err);
   gr_sigEff[ij]->Write();//SetPoint(i_r,i_r,outFOMresults.signal_eff);
   gr_par0[ij]->Write();
   gr_par1[ij]->Write();
   gr_par2[ij]->Write();
   gr_par3[ij]->Write();
 }
 //cout<<" I have come till here "<<endl;

 neww->Close();
 csvFile.close();
 //std::cout << "CSV saved as optimization_scan.csv" << std::endl;
//  h3_sig->Draw("BOX2Z");

  // -----------------------------
  // 5. Save outputs
  // -----------------------------
 // c1->SaveAs("significance_scan_3D.png");

 for (int jj =0;jj<n_files;jj++){
   hist_list_Bjets.push_back(gr_significance[jj]);
   hist_list_bkgY.push_back(gr_bkgYield[jj]);
   hist_list_bkgModelErr.push_back(gr_bkgModelError[jj]);
   hist_list_bkgErr.push_back(gr_bkgError[jj]);
   hist_list_bkgFitfail.push_back(gr_bkgFitfail[jj]);
   hist_list_signalEff.push_back(gr_sigEff[jj]);
   hist_list_par0.push_back(gr_par0[jj]);//->SetPoint(nextPt, (double)i_r, outFOMresults.parVals[0]);
   hist_list_par1.push_back(gr_par1[jj]);
   hist_list_par2.push_back(gr_par2[jj]);
    hist_list_par3.push_back(gr_par3[jj]);
 }

 // 30% extra room for linear plots, more room for potentially log plots
double dyn_ymax_sig      = getDynamicMax(hist_list_Bjets, 1.4);       
double dyn_ymax_bkgY     = getDynamicMax(hist_list_bkgY, 5.0); // 5x for log plots
double dyn_ymax_bkgModE  = getDynamicMax(hist_list_bkgModelErr, 1.4);
double dyn_ymax_bkgErr   = getDynamicMax(hist_list_bkgErr, 1.4);
double dyn_ymax_sigEff   = getDynamicMax(hist_list_signalEff, 1.4);

double dyn_ymax_par0     = getDynamicMax(hist_list_par0, 1.4);
double dyn_ymax_par1     = getDynamicMax(hist_list_par1, 1.4);
double dyn_ymax_par2     = getDynamicMax(hist_list_par2, 1.4);
double dyn_ymax_par3     = getDynamicMax(hist_list_par3, 1.4);
 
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
	  sprintf(full_path,"%s/significance_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  sprintf(full_path1,"%s/bkgYield_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  sprintf(full_path2,"%s/bkgModelError_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  sprintf(full_path3,"%s/bkgError_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  sprintf(full_path4,"%s/bkgFlag_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  sprintf(full_path5,"%s/sigEff_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[0].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  generate_1Dplot(hist_list_Bjets,hist_list_Bjets,full_path,xTitle.c_str(),"#frac{#epsilon}{(2.5+#sqrt{B}+#sigma_{B}}",energy,rebin[0],yminn,dyn_ymax_sig,xminn,350,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_bkgY,hist_list_bkgY,full_path1,xTitle.c_str(),"Bkg Yield",energy,rebin[0],yminn,dyn_ymax_bkgY,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_bkgModelErr,hist_list_bkgModelErr,full_path2,xTitle.c_str(),"Frac. Bkg Mod. Err",energy,rebin[0],yminn,dyn_ymax_bkgModE,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_bkgErr,hist_list_bkgErr,full_path3,xTitle.c_str(),"Frac.Bkg Error (#sigma_{B})",energy,rebin[0],yminn,dyn_ymax_bkgErr,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_bkgFitfail,hist_list_bkgFitfail,full_path4,xTitle.c_str(),"Fit fail",energy,rebin[0],-2,2,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);

      generate_1Dplot(hist_list_signalEff,hist_list_signalEff,full_path5,xTitle.c_str(),"Signal Eff",energy,rebin[0],0,dyn_ymax_sigEff,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);

      char* full_path_par0 = new char[2000];
      char* full_path_par1 = new char[2000];
      char* full_path_par2 = new char[2000];
      char* full_path_par3 = new char[2000];

sprintf(full_path_par0,"%s/fitPar0_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());
sprintf(full_path_par1,"%s/fitPar1_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());
 sprintf(full_path_par2,"%s/fitPar2_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());
sprintf(full_path_par3,"%s/fitPar3_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());
 generate_1Dplot(hist_list_par0, hist_list_par0, full_path_par0, xTitle.c_str(), "Param 0 (Norm)", energy, rebin[0], 0, dyn_ymax_par0, xminn, xmaxx, region.c_str(), false, true, false, true, legend_texts_v1, legend_title[0].c_str(), Model);
generate_1Dplot(hist_list_par1, hist_list_par1, full_path_par1, xTitle.c_str(), "Param 1 (Slope/Pow)", energy, rebin[0], 0, dyn_ymax_par1, xminn, xmaxx, region.c_str(), false, false, false, true, legend_texts_v1, legend_title[0].c_str(), Model);
generate_1Dplot(hist_list_par2, hist_list_par2, full_path_par2, xTitle.c_str(), "Param 2", energy, rebin[0], 0, dyn_ymax_par2, xminn, xmaxx, region.c_str(), false, true, fals\
e, true, legend_texts_v1, legend_title[0].c_str(), Model);
generate_1Dplot(hist_list_par3, hist_list_par3, full_path_par3, xTitle.c_str(), "Param 3", energy, rebin[0], -10, dyn_ymax_par3, xminn, xmaxx, region.c_str(), false, false, false, true, legend_texts_v1, legend_title[0].c_str(), Model);

 
	}
      else
	{
	  sprintf(full_path,"%s/significance_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[1].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  sprintf(full_path1,"%s/bkgYield_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[1].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
          sprintf(full_path2,"%s/bkgModelError_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[1].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
          sprintf(full_path3,"%s/bkgError_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[1].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
          sprintf(full_path4,"%s/bkgFlag_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[1].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());
	  sprintf(full_path5,"%s/sigEff_%s_%s_%s_%s_%s_%s",pathname.c_str(),varName[1].c_str(),model.c_str(),gluino_m.c_str(),variableScan.c_str(),pngname.c_str(), methodSignif.c_str());


	
	
      generate_1Dplot(hist_list_Bjets,hist_list_Bjets,full_path,xTitle.c_str(),"#frac{#epsilon}{(2.5+#sqrt{B}+#sigma_{B}}",energy,rebin[0],yminn,dyn_ymax_sig,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);

      generate_1Dplot(hist_list_bkgY,hist_list_bkgY,full_path1,xTitle.c_str(),"Bkg Yield",energy,rebin[0],yminn,dyn_ymax_bkgY,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_bkgModelErr,hist_list_bkgModelErr,full_path2,xTitle.c_str(),"Frac.Bkg Mod. Err",energy,rebin[0],yminn,dyn_ymax_bkgModE,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_bkgErr,hist_list_bkgErr,full_path3,xTitle.c_str(),"Frac.Bkg Error (#sigma_{B})",energy,rebin[0],yminn,dyn_ymax_bkgErr,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_bkgFitfail,hist_list_bkgFitfail,full_path4,xTitle.c_str(),"Fit fail",energy,rebin[0],-2,2,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);

      generate_1Dplot(hist_list_signalEff,hist_list_signalEff,full_path5,xTitle.c_str(),"Signal Eff",energy,rebin[0],0,dyn_ymax_sigEff,xminn,xmaxx,region.c_str(),false,true,false,true,legend_texts_v1,legend_title[0].c_str(), Model);
      char* full_path_par0 = new char[2000];
      char* full_path_par1 = new char[2000];
        char* full_path_par2 = new char[2000];
      char* full_path_par3 = new char[2000];

      sprintf(full_path_par0,"%s/fitPar0_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());
      sprintf(full_path_par1,"%s/fitPar1_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());
       sprintf(full_path_par2,"%s/fitPar2_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());
sprintf(full_path_par3,"%s/fitPar3_%s_%s_%s_%s_%s_%s", pathname.c_str(), varName[0].c_str(), model.c_str(), gluino_m.c_str(), variableScan.c_str(), pngname.c_str(), methodSignif.c_str());

      generate_1Dplot(hist_list_par0, hist_list_par0, full_path_par0, xTitle.c_str(), "Param 0 (Norm)", energy, rebin[0], 0, dyn_ymax_par0, xminn, xmaxx, region.c_str(), false, true, false, true, legend_texts_v1, legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_par1, hist_list_par1, full_path_par1, xTitle.c_str(), "Param 1 (Slope/Pow)", energy, rebin[0], 0, dyn_ymax_par1, xminn, xmaxx, region.c_str(), false, false, false, true, legend_texts_v1, legend_title[0].c_str(), Model);
      generate_1Dplot(hist_list_par2, hist_list_par2, full_path_par2, xTitle.c_str(), "Param 2", energy, rebin[0], 0,dyn_ymax_par2 , xminn, xmaxx, region.c_str(), false, true, false, true, legend_texts_v1, legend_title[0].c_str(), Model);
generate_1Dplot(hist_list_par3, hist_list_par3, full_path_par3, xTitle.c_str(), "Param 3", energy, rebin[0], -10, dyn_ymax_par3, xminn, xmaxx, region.c_str(), false, false, false, true, legend_texts_v1, legend_title[0].c_str(), Model);

	}
}
      





