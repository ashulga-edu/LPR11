#include <vcl.h>
#pragma hdrstop

#include "LPR11_main.h"
#include <math.h>

#pragma package(smart_init)
#pragma resource "*.dfm"

TMainForm1 *MainForm1;

class Telement {
protected:
    Telement *left;
    Telement *right;
public:
    Telement(Telement *L = NULL, Telement *R = NULL)
        : left(L), right(R) {}

    virtual ~Telement() {
        delete left;
        delete right;
    }

    virtual double rezult() = 0;
    virtual Telement* copy() = 0;
    virtual Telement* differ() = 0;
    virtual void setVars(double xVal, double rVal) {
        if (left) left->setVars(xVal, rVal);
        if (right) right->setVars(xVal, rVal);
    }
    virtual AnsiString toString() = 0;
};

class RealNode : public Telement {
    double value;
public:
    RealNode(double v = 0.0) : Telement(NULL, NULL), value(v) {}

    double rezult() { return value; }
    Telement* copy() { return new RealNode(value); }
    Telement* differ() { return new RealNode(0.0); }
    void setVars(double xVal, double rVal) { }
    AnsiString toString() { return FloatToStr(value); }
};

class VarNode : public Telement {
    wchar_t name;
    double value;
public:
    VarNode(wchar_t n) : Telement(NULL, NULL), name(n), value(0.0) {}

    double rezult() { return value; }
    Telement* copy() { return new VarNode(name); }
    Telement* differ() {
        if (name == L'x' || name == L'X')
            return new RealNode(1.0);
        return new RealNode(0.0);
    }
    void setVars(double xVal, double rVal) {
        if (name == L'x' || name == L'X')
            value = xVal;
        else if (name == L'r' || name == L'R')
            value = rVal;
    }
    AnsiString toString() {
        AnsiString s;
        s += name;
        return s;
    }
};

class PlusNode : public Telement {
public:
    PlusNode(Telement *L, Telement *R) : Telement(L, R) {}

    double rezult() { return left->rezult() + right->rezult(); }
    Telement* copy() { return new PlusNode(left->copy(), right->copy()); }
    Telement* differ() {
        return new PlusNode(left->differ(), right->differ());
    }
    AnsiString toString() {
        return "(" + left->toString() + "+" + right->toString() + ")";
    }
};

class MinusNode : public Telement {
public:
    MinusNode(Telement *L, Telement *R) : Telement(L, R) {}

    double rezult() { return left->rezult() - right->rezult(); }
    Telement* copy() { return new MinusNode(left->copy(), right->copy()); }
    Telement* differ() {
        return new MinusNode(left->differ(), right->differ());
    }
    AnsiString toString() {
        return "(" + left->toString() + "-" + right->toString() + ")";
    }
};

class MultNode : public Telement {
public:
    MultNode(Telement *L, Telement *R) : Telement(L, R) {}

    double rezult() { return left->rezult() * right->rezult(); }
    Telement* copy() { return new MultNode(left->copy(), right->copy()); }
    Telement* differ() {
        return new PlusNode(
            new MultNode(left->differ(), right->copy()),
            new MultNode(left->copy(), right->differ())
        );
    }
    AnsiString toString() {
        return "(" + left->toString() + "*" + right->toString() + ")";
    }
};

class DivNode : public Telement {
public:
    DivNode(Telement *L, Telement *R) : Telement(L, R) {}

    double rezult() { return left->rezult() / right->rezult(); }
    Telement* copy() { return new DivNode(left->copy(), right->copy()); }
    Telement* differ() {
        return new DivNode(
            new MinusNode(
                new MultNode(left->differ(), right->copy()),
                new MultNode(left->copy(), right->differ())
            ),
            new MultNode(right->copy(), right->copy())
        );
    }
    AnsiString toString() {
        return "(" + left->toString() + "/" + right->toString() + ")";
    }
};

class SinNode : public Telement {
public:
    SinNode(Telement *node) : Telement(node, NULL) {}

    double rezult();
    Telement* copy();
    Telement* differ();
    AnsiString toString();
};

class CosNode : public Telement {
public:
    CosNode(Telement *node) : Telement(node, NULL) {}

    double rezult();
    Telement* copy();
    Telement* differ();
    AnsiString toString();
};

double SinNode::rezult() {
    return sin(left->rezult());
}

Telement* SinNode::copy() {
    return new SinNode(left->copy());
}

Telement* SinNode::differ() {
    return new MultNode(left->differ(), new CosNode(left->copy()));
}

AnsiString SinNode::toString() {
    return "sin(" + left->toString() + ")";
}

double CosNode::rezult() {
    return cos(left->rezult());
}

Telement* CosNode::copy() {
    return new CosNode(left->copy());
}

Telement* CosNode::differ() {
    return new MultNode(new RealNode(-1.0), new SinNode(left->copy()));
}

AnsiString CosNode::toString() {
    return "cos(" + left->toString() + ")";
}

int PosFromEnd(const AnsiString &s, char op)
{
    int depth = 0;
    for (int i = s.Length(); i >= 1; --i) {
        wchar_t c = s[i];
        if (c == L')')
            depth++;
        else if (c == L'(')
            depth--;
        else if (depth == 0 && c == op)
            return i;
    }
    return 0;
}

bool HasOuterBrackets(const AnsiString &s)
{
    int len = s.Length();
    if (len < 2) return false;
    if (s[1] != L'(' || s[len] != L')') return false;

    int depth = 0;
    for (int i = 1; i <= len; ++i) {
        wchar_t c = s[i];
        if (c == L'(')
            depth++;
        else if (c == L')') {
            depth--;
            if (depth == 0 && i < len)
                return false;
        }
    }
    return true;
}

Telement* form(AnsiString s)
{
    s = s.Trim();
    int len = s.Length();
    if (len == 0)
        return new RealNode(0.0);

    while (HasOuterBrackets(s)) {
        s = s.SubString(2, s.Length() - 2);
    }
    len = s.Length();

    int p;
    AnsiString leftStr, rightStr;

    p = PosFromEnd(s, '+');
    if (p > 1) {
        leftStr  = s.SubString(1, p - 1);
        rightStr = s.SubString(p + 1, len - p);
        return new PlusNode(form(leftStr), form(rightStr));
    }

    p = PosFromEnd(s, '-');
    if (p > 1) {
        leftStr  = s.SubString(1, p - 1);
        rightStr = s.SubString(p + 1, len - p);
        return new MinusNode(form(leftStr), form(rightStr));
    }

    p = PosFromEnd(s, '*');
    if (p > 1) {
        leftStr  = s.SubString(1, p - 1);
        rightStr = s.SubString(p + 1, len - p);
        return new MultNode(form(leftStr), form(rightStr));
    }

    p = PosFromEnd(s, '/');
    if (p > 1) {
        leftStr  = s.SubString(1, p - 1);
        rightStr = s.SubString(p + 1, len - p);
        return new DivNode(form(leftStr), form(rightStr));
    }

    AnsiString low = s.LowerCase();
    len = low.Length();

    if (len >= 5 && low.SubString(1, 4) == "sin(" && low[len] == L')') {
        AnsiString inside = s.SubString(5, len - 4 - 1);
        return new SinNode(form(inside));
    }

    if (len >= 5 && low.SubString(1, 4) == "cos(" && low[len] == L')') {
        AnsiString inside = s.SubString(5, len - 4 - 1);
        return new CosNode(form(inside));
    }

    if (low == "x")
        return new VarNode(L'x');
    if (low == "r")
        return new VarNode(L'r');

    double v = s.ToDouble();
    return new RealNode(v);
}

__fastcall TMainForm1::TMainForm1(TComponent* Owner)
    : TForm(Owner)
{
    if (ComboPrec->Items->Count > 0 && ComboPrec->ItemIndex < 0)
        ComboPrec->ItemIndex = 0;
    if (ComboOrder->Items->Count > 0 && ComboOrder->ItemIndex < 0)
        ComboOrder->ItemIndex = 0;
}

void __fastcall TMainForm1::BtnCalcClick(TObject *Sender)
{
    EditXVal->Clear();
    EditSVal->Clear();
    EditVVal->Clear();
    EditAVal->Clear();
    EditD3Val->Clear();
    MemoDeriv->Lines->Clear();

    Telement *xTree = NULL;
    Telement *rTree = NULL;
    Telement *sTree = NULL;
    Telement *s1 = NULL;
    Telement *s2 = NULL;
    Telement *s3 = NULL;

    try {
        if (EditXExpr->Text.Trim().IsEmpty())
            throw Exception(L"Поле для x порожнє");
        if (EditSExpr->Text.Trim().IsEmpty())
            throw Exception(L"Поле для s(x) порожнє");

        xTree = form(EditXExpr->Text);

        AnsiString rText = EditRExpr->Text.Trim();
        if (rText.IsEmpty())
            rText = "0";
        rTree = form(rText);

        sTree = form(EditSExpr->Text);

        s1 = sTree->differ();
        s2 = s1->differ();
        s3 = s2->differ();

        double xVal = xTree->rezult();
        double rVal = rTree->rezult();

        sTree->setVars(xVal, rVal);
        s1->setVars(xVal, rVal);
        s2->setVars(xVal, rVal);
        s3->setVars(xVal, rVal);

        int digits = 2;
        if (ComboPrec->ItemIndex >= 0)
            digits = StrToInt(ComboPrec->Items->Strings[ComboPrec->ItemIndex]);

        int precision = 15;

        EditXVal->Text = FloatToStrF(xVal, ffFixed, precision, digits);
        EditSVal->Text = FloatToStrF(sTree->rezult(), ffFixed, precision, digits);
        EditVVal->Text = FloatToStrF(s1->rezult(), ffFixed, precision, digits);
        EditAVal->Text = FloatToStrF(s2->rezult(), ffFixed, precision, digits);
        EditD3Val->Text = FloatToStrF(s3->rezult(), ffFixed, precision, digits);

        int order = 1;
        if (ComboOrder->ItemIndex >= 0)
            order = StrToInt(ComboOrder->Items->Strings[ComboOrder->ItemIndex]);

        Telement *dTree = NULL;
        if (order == 1)
            dTree = s1;
        else if (order == 2)
            dTree = s2;
        else
            dTree = s3;

        if (dTree) {
            AnsiString expr = dTree->toString();
            MemoDeriv->Lines->Add(expr);
        }
    }
    catch (const Exception &e) {
        ShowMessage(L"Помилка обчислень: " + e.Message);
    }
    catch (...) {
        ShowMessage(L"Невідома помилка обчислень");
    }

    delete xTree;
    delete rTree;
    delete sTree;
    delete s1;
    delete s2;
    delete s3;
}

void __fastcall TMainForm1::BtnClearClick(TObject *Sender)
{
    EditXExpr->Clear();
    EditSExpr->Clear();
    EditRExpr->Clear();
    EditXVal->Clear();
    EditSVal->Clear();
    EditVVal->Clear();
    EditAVal->Clear();
    EditD3Val->Clear();
    MemoDeriv->Lines->Clear();
    ActiveControl = EditXExpr;
}

void __fastcall TMainForm1::BtnExitClick(TObject *Sender)
{
    Close();
}

void __fastcall TMainForm1::ComboPrecChange(TObject *Sender)
{
    BtnCalcClick(Sender);
}

void __fastcall TMainForm1::ComboOrderChange(TObject *Sender)
{
    BtnCalcClick(Sender);
}

