#ifndef LPR11_mainH
#define LPR11_mainH

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>

class TMainForm1 : public TForm
{
__published:
    TButton *BtnCalc;
    TButton *BtnClear;
    TButton *BtnExit;
    TComboBox *ComboPrec;

    TGroupBox *GroupAnalytic;
    TComboBox *ComboOrder;
    TLabel *LabelDeriv;
    TLabel *LabelOrder;
    TMemo *MemoDeriv;

    TGroupBox *GroupInput;
    TEdit *EditRExpr;
    TEdit *EditSExpr;
    TEdit *EditXExpr;
    TLabel *LabelR;
    TLabel *LabelS;
    TLabel *LabelX;

    TGroupBox *GroupResult;
    TEdit *EditAVal;
    TEdit *EditD3Val;
    TEdit *EditSVal;
    TEdit *EditVVal;
    TEdit *EditXVal;
    TLabel *LabelAVal;
    TLabel *LabelD3Val;
    TLabel *LabelSVal;
    TLabel *LabelVVal;
    TLabel *LabelXVal;

    TLabel *LabelPrec;

    void __fastcall BtnCalcClick(TObject *Sender);
    void __fastcall BtnClearClick(TObject *Sender);
    void __fastcall BtnExitClick(TObject *Sender);
    void __fastcall ComboPrecChange(TObject *Sender);
    void __fastcall ComboOrderChange(TObject *Sender);

public:
    __fastcall TMainForm1(TComponent* Owner);
};

extern PACKAGE TMainForm1 *MainForm1;

#endif

