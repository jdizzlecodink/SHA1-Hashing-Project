#include <wx/wx.h>
#include <wx/textdlg.h>
#include <iomanip>
#include <sstream>
#include <ctime>
#include "sha1.h"


using namespace std;

SHA1 checksum; //this is used to integrate SHA1 into our program

string hashPassword(const string& password)
{

    checksum.update(password);
    const string hash = checksum.final();

    string saltedPassword = hash;

    return hash;
    
}

class PasswordHashApp : public wxApp
{
public:
    virtual bool OnInit();
};

class PasswordHashFrame : public wxFrame
{
public:
    PasswordHashFrame(const wxString& title, const wxPoint& pos, const wxSize& size);

private:
    wxTextCtrl* passwordTextCtrl;
    wxTextCtrl* saltTextCtrl;
    wxTextCtrl* hashedPasswordTextCtrl;

    void OnHash(wxCommandEvent& event);
    void OnQuit(wxCommandEvent& event);

    wxDECLARE_EVENT_TABLE();
};

wxBEGIN_EVENT_TABLE(PasswordHashFrame, wxFrame)
EVT_BUTTON(wxID_ANY, PasswordHashFrame::OnHash)
EVT_MENU(wxID_EXIT, PasswordHashFrame::OnQuit)
wxEND_EVENT_TABLE()

wxIMPLEMENT_APP(PasswordHashApp);

bool PasswordHashApp::OnInit()
{
    PasswordHashFrame* frame = new PasswordHashFrame("Password Hashing Tool", wxPoint(50, 50), wxSize(400, 300));

    frame->Show(true);
    return true;
}


PasswordHashFrame::PasswordHashFrame(const wxString& title, const wxPoint& pos, const wxSize& size)
    : wxFrame(NULL, wxID_ANY, title, pos, size)
{

    wxMenu* menuFile = new wxMenu;
    menuFile->Append(wxID_EXIT, "E&xit\tAlt-X", "Quit this program");

    wxMenuBar* menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "&File");

    SetMenuBar(menuBar);

    wxPanel* panel = new wxPanel(this, wxID_ANY);

    wxStaticText* passwordLabel = new wxStaticText(panel, wxID_ANY, "Enter Password:");

    passwordTextCtrl = new wxTextCtrl(panel, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);

    wxButton* hashButton = new wxButton(panel, wxID_ANY, "Hash Password");





    wxStaticText* hashedPasswordLabel = new wxStaticText(panel, wxID_ANY, "Hashed Password:");
    hashedPasswordTextCtrl = new wxTextCtrl(panel, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY);

    wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(passwordLabel, 0, wxALL, 7);
    sizer->Add(passwordTextCtrl, 0, wxEXPAND | wxALL, 5);
    sizer->Add(hashButton, 0, wxEXPAND | wxALL, 5);
    sizer->Add(hashedPasswordLabel, 0, wxALL, 5);
    sizer->Add(hashedPasswordTextCtrl, 0, wxEXPAND | wxALL, 5);

    panel->SetSizerAndFit(sizer);
    SetSize(size);
}

void PasswordHashFrame::OnHash(wxCommandEvent& event)
{

    // Get user input for the password
    wxString password = passwordTextCtrl->GetValue();
 

    // Hash the password with the salt
    wxString hashedPassword = wxString::FromUTF8(hashPassword(password.ToStdString()));

    // Display the results
    hashedPasswordTextCtrl->SetValue(hashedPassword);
}

void PasswordHashFrame::OnQuit(wxCommandEvent& event)
{

    Close();
}


