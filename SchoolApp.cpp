#include "SchoolApp.h"
#include <QOverload>
#include <QApplication>
#include <algorithm>
#include <set>
#include <QHeaderView>
#include <QDir>
#include <QFileDialog>
#include <QIcon>
#include <atomic>
#include <QCoreApplication>
#include <QScreen>
#include <QGuiApplication>
#include <grpcpp/security/credentials.h>
#include <fstream>
#include <QDateEdit>
#include <QProgressDialog>
#include <QInputDialog>

SchoolApp::SchoolApp(QWidget *parent) : QMainWindow(parent), client(grpc::CreateChannel(
                                                                 "100.115.153.39:50051", grpc::InsecureChannelCredentials()))
{
    /*std::string root_cert=LoadFile("/home/kevin-ouma/fullchain.crt");
    grpc::SslCredentialsOptions ssl_opts;
    if(!root_cert.empty()){
        ssl_opts.pem_root_certs = std::move(root_cert);
    }
    //ssl_opts.server_host_override = "kevin-ouma.tail3aad27.ts.net";
    auto channel_creds = grpc::SslCredentials(ssl_opts);
    client=SchoolClient((grpc::CreateChannel("kevin-ouma.tail3aad27.ts.net:50051", channel_creds)));*/

    setWindowTitle("School Management System");
    resize(500, 400);
    stack = new QStackedWidget(this);
    setCentralWidget(stack);

    SetupLoginPage();
    stack->addWidget(loginPage);
    stack->setCurrentWidget(loginPage);
}
SchoolApp::~SchoolApp() { studegrademodels.clear(); }

std::string SchoolApp::LoadFile(const std::string &path)
{
    std::ifstream file(path, std::ios::in);
    if (!file.is_open())
    {
        std::cerr << "ERROR: Cannot open " << path << std::endl;
        return "";
    }
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    return content;
}
void SchoolApp::builddeveloperpage()
{
    if (currentUser.role != "DEVELOPER")
        return;
    developerpage = new QWidget();
    developerpage->setStyleSheet(setpagestyle());

    QVBoxLayout *vlayout = new QVBoxLayout(developerpage);
    QPlainTextEdit *title = new QPlainTextEdit("Manage Schools using Nyol Manager here:");
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    QPushButton *invoicebtn = new QPushButton("Invoice");
    QPushButton *receiptbtn = new QPushButton("Receipt");
    QPushButton *createschoolbtn = new QPushButton("Create School");
    QPushButton *deleteschoolbtn = new QPushButton("Delete School");
    QPushButton *backbtn = new QPushButton("Back to Home");

    vlayout->addWidget(title);
    QGridLayout *grid = new QGridLayout();
    grid->addWidget(createschoolbtn, 0, 0);
    grid->addWidget(deleteschoolbtn, 0, 1);
    grid->addWidget(invoicebtn, 1, 0);
    grid->addWidget(receiptbtn, 1, 1);
    vlayout->addLayout(grid);
    vlayout->addWidget(backbtn);
    vlayout->addStretch();
    buildInvoicePage();
    buildReceiptPage();
    buildcreateschoolpage();

    stack->addWidget(invoicepage);
    stack->addWidget(receiptpage);
    stack->addWidget(createschoolpage);

    connect(invoicebtn, &QPushButton::clicked, this, [this]()
            {
        if(currentUser.role!="DEVELOPER")return;
        stack->setCurrentWidget(invoicepage); });
    connect(receiptbtn, &QPushButton::clicked, this, [this]()
            {
        if(currentUser.role!="DEVELOPER")return;
        stack->setCurrentWidget(receiptpage); });
    connect(createschoolbtn, &QPushButton::clicked, this, [this]()
            {
        if(currentUser.role!="DEVELOPER")return;
        stack->setCurrentWidget(createschoolpage); });
    connect(backbtn, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(homepage); });
}
void SchoolApp::buildcreateschoolpage()
{
    createschoolpage = new QWidget();
    createschoolpage->setStyleSheet(setpagestyle());
    QVBoxLayout *vlayout = new QVBoxLayout(createschoolpage);

    auto *title = new QPlainTextEdit("Enter School details to add a new school");
    title->setMaximumHeight(55);

    auto *namelabel = new QLabel("Enter the name of the school:");
    auto *nameinput = new QLineEdit();
    auto *namehbox = new QHBoxLayout();
    namehbox->addWidget(namelabel);
    namehbox->addWidget(nameinput);
    namehbox->addStretch();

    auto *addresslabel = new QLabel("School address:");
    auto *addressinput = new QLineEdit();
    auto *addresshbox = new QHBoxLayout();
    addresshbox->addWidget(addresslabel);
    addresshbox->addWidget(addressinput);
    addresshbox->addStretch();

    auto *emaillabel = new QLabel("Enter the email:");
    auto *emailinput = new QLineEdit();
    // emailinput->setPlaceholder("optional");
    auto *emailhbox = new QHBoxLayout();
    emailhbox->addWidget(emaillabel);
    emailhbox->addWidget(emailinput);
    emailhbox->addStretch();

    auto *idlabel = new QLabel("School id:");
    auto *idinput = new QLineEdit();
    auto *idhbox = new QHBoxLayout();
    idhbox->addWidget(idlabel);
    idhbox->addWidget(idinput);
    idhbox->addStretch();

    auto *mottolabel = new QLabel("School motto:");
    auto *mottoinput = new QLineEdit();
    auto *mottohbox = new QHBoxLayout();
    mottohbox->addWidget(mottolabel);
    mottohbox->addWidget(mottoinput);
    mottohbox->addStretch();

    auto *categorylabel = new QLabel("Select the School category:");
    auto *categorycombo = new QComboBox();
    auto *categoryhbox = new QHBoxLayout();
    categoryhbox->addWidget(categorylabel);
    categoryhbox->addWidget(categorycombo);
    categoryhbox->addStretch();
    categorycombo->addItems({"--select--", "JUNIOR", "SECONDARY"});

    vlayout->addWidget(title);
    vlayout->addLayout(namehbox);
    vlayout->addLayout(addresshbox);
    vlayout->addLayout(emailhbox);
    vlayout->addLayout(idhbox);
    vlayout->addLayout(mottohbox);
    vlayout->addLayout(categoryhbox);

    QPushButton *savebtn = new QPushButton("save");
    QPushButton *backbtn = new QPushButton("back");
    auto *btnhbox = new QHBoxLayout();
    btnhbox->addWidget(savebtn);
    btnhbox->addWidget(backbtn);

    vlayout->addLayout(btnhbox);

    connect(backbtn, &QPushButton::clicked, this, [this, nameinput, emailinput, idinput, addressinput, categorycombo, mottoinput]()
            {
        if(nameinput)nameinput->clear();
        if(emailinput)emailinput->clear();
        if(idinput)idinput->clear();
        if(addressinput)addressinput->clear();
        categorycombo->setCurrentIndex(0);
        if(mottoinput)mottoinput->clear();

        stack->setCurrentWidget(developerpage); });
    connect(savebtn, &QPushButton::clicked, this, [this, nameinput, emailinput, idinput, addressinput, categorycombo, mottoinput]()
            {
        auto schoolname=nameinput->text().trimmed();
        auto email=emailinput->text().trimmed();
        auto address=addressinput->text().trimmed();
        auto motto=mottoinput->text().trimmed();
        auto category=categorycombo->currentText();
        auto schoolid=idinput->text().trimmed();
        if(schoolname.isEmpty()){
            QMessageBox::warning(this,"empty field","School name is required!");
            return;
        }
        if(address.isEmpty()||motto.isEmpty()){
            QMessageBox::warning(this,"empty field","Motto and address are required!");
            return;
        }
        if(schoolid.isEmpty()){
            QMessageBox::warning(this,"empty field","School id is required!");
            return;
        }
        if(category.contains("select")){
            QMessageBox::warning(this,"no selection","Please select the category!");
            return;
        }
        QFuture<void>future=QtConcurrent::run([this,schoolname,email,address,motto,category,schoolid](){
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                auto S_id="Developder";

                School::school new_school;
                new_school.set_name(schoolname.toStdString());
                new_school.set_address(address.toStdString());
                new_school.set_email(email.toStdString());
                new_school.set_school_id(schoolid.toStdString());
                new_school.set_school_motto(motto.toStdString());
                new_school.set_status(School::SubscriptionStatus::GRACE);

                School::Category cat=School::Category::JUNIOR;
                if(School::Category_Parse(category.toStdString(),&cat)){
                    new_school.set_category(cat);
                }
                else{
                    new_school.set_category(School::Category::JUNIOR);
                }
                auto response=client.CreateSchool(new_school,user,S_id);
                QMetaObject::invokeMethod(this,[this,response](){
                    QMessageBox::information(this,"Success",QString::fromStdString(response));
                },Qt::QueuedConnection);


            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(e.what())](){
                    if(msg.contains("Connection timed out")||msg.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }
                    QMessageBox::critical(this,"Error",msg);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(e.what())](){
                    QMessageBox::critical(this,"Error ",msg);
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::critical(this,"Error","An unknown error occurred while creating the school.");
                 },Qt::QueuedConnection);
            }
        });
        QFutureWatcher<void>* watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher,nameinput,emailinput,idinput,addressinput,categorycombo,mottoinput](){
            if(!safewatcher)return;
            if(nameinput)nameinput->clear();
            if(emailinput)emailinput->clear();
            if(idinput)idinput->clear();
            if(addressinput)addressinput->clear();
            categorycombo->setCurrentIndex(0);
            if(mottoinput)mottoinput->clear();
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });
}

void SchoolApp::SetupHomePage()
{
    homepage = new QWidget();
    homepage->setStyleSheet(setpagestyle());

    vboxhome = new QVBoxLayout(homepage);
    vboxhome->setSpacing(20);
    vboxhome->setContentsMargins(20, 10, 20, 10);
    QString text = "Welcome " + currentUser.teachername + "!\nManage your learner's assessments with just a tap on your device.";

    QPlainTextEdit *welcome = new QPlainTextEdit(text, homepage);
    welcome->setMaximumHeight(120);
    welcome->setStyleSheet("background-color: #1f1f1f;color: #eaeaea;border-radius:12px;padding:12px;");
    welcome->setReadOnly(true);
    welcome->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);

    vboxhome->addWidget(welcome);
    if (studentlist->rowCount() <= 0)
    {
        LoadStudents();
    }
    int totl_learners = studentlist->rowCount();
    QString studentText = QString::number(totl_learners) + "\nLEARNERS";
    StudentButton = new QPushButton(studentText);

    if (teachermodel->rowCount() <= 0)
        LoadTeachers();
    QString teacherText = QString::number(teachermodel->rowCount()) + "\nTEACHERS";
    TeacherButton = new QPushButton(teacherText);
    GradeButton = new QPushButton("GRADES");
    ExamButton = new QPushButton("ASSESSMENTS");
    QGridLayout *gridbox = new QGridLayout();

    juniorbtn = new QPushButton("View Assessment Analysis for Junior");
    if (school_details.category == "SECONDARY")
    {
        primarybtn = new QPushButton("Click here to view the Exam Analysis");
        juniorbtn->setVisible(false);
    }
    else
    {
        primarybtn = new QPushButton("View Assessment Analysis for Primary");
    }
    primarybtn->setMaximumWidth(300);
    juniorbtn->setMaximumWidth(300);

    gridbox->addWidget(StudentButton, 0, 0);
    gridbox->addWidget(TeacherButton, 0, 1);
    gridbox->addWidget(GradeButton, 1, 0);
    gridbox->addWidget(ExamButton, 1, 1);

    vboxhome->addLayout(gridbox, Qt::AlignCenter);
    vboxhome->addWidget(primarybtn, 0, Qt::AlignHCenter);
    vboxhome->addWidget(juniorbtn, 0, Qt::AlignHCenter);
    vboxhome->addStretch();

    connect(StudentButton, &QPushButton::clicked, this, &SchoolApp::onStudentClicked);
    connect(TeacherButton, &QPushButton::clicked, this, &SchoolApp::onTeacherClicked);
    connect(GradeButton, &QPushButton::clicked, this, &SchoolApp::onGradeClicked);
    connect(ExamButton, &QPushButton::clicked, this, &SchoolApp::onExamClicked);

    SetupStudentPage();
    SetupTeacherPage();
    SetupGradePage();
    SetupExamPage();
    buildReceiptPage();
    buildInvoicePage();
    buildschoolpage();

    stack->addWidget(studentpage);
    stack->addWidget(teacherpage);
    stack->addWidget(gradepage);
    stack->addWidget(exampage);
    stack->addWidget(receiptpage);
    stack->addWidget(invoicepage);
    stack->addWidget(schoolpage);

    Analysis();
}
void SchoolApp::SetupStudentPage()
{
    studentpage = new QWidget();
    studentpage->setStyleSheet(setpagestyle());
    auto *title = new QPlainTextEdit("You can manage students here:");
    title->setMaximumHeight(70);
    QVBoxLayout *vbox = new QVBoxLayout(studentpage);
    vbox->addWidget(title);

    QHBoxLayout *hbox = new QHBoxLayout();
    AddStudentButton = new QPushButton("Add Student", studentpage);
    changeSubjectButton = new QPushButton("Subject", studentpage);
    SearchStudentButton = new QPushButton("Update Student", studentpage);

    hbox->addWidget(AddStudentButton);
    hbox->addWidget(changeSubjectButton);
    hbox->addWidget(SearchStudentButton);
    if (!isAdmin())
    {
        AddStudentButton->setVisible(false);
        // changeSubjectButton->setVisible(false);
    }
    // vbox->addWidget(StudentTable);
    vbox->addLayout(hbox);

    buildAddStudentPage();
    buildChangeSubjectPage();
    buildSearchStudentPage();

    stack->addWidget(addstudentpage);
    stack->addWidget(changesubjectpage);
    stack->addWidget(searchstudentpage);
    stack->addWidget(editStudentPage);

    QPushButton *back = new QPushButton("back", studentpage);
    vbox->addWidget(back);

    connect(AddStudentButton, &QPushButton::clicked, this, &SchoolApp::AddStudentClicked);
    connect(SearchStudentButton, &QPushButton::clicked, this, &SchoolApp::SearchStudentClicked);
    connect(changeSubjectButton, &QPushButton::clicked, this, &SchoolApp::ChangeSubjectClicked);
    connect(back, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(homepage); });
}
void SchoolApp::buildAddStudentPage()
{
    addstudentpage = new QWidget();
    addstudentpage->setStyleSheet(setpagestyle());

    QVBoxLayout *vlayout = new QVBoxLayout(addstudentpage);
    QPlainTextEdit *title = new QPlainTextEdit("Add student's details:", addstudentpage);
    title->setMaximumHeight(60);
    title->setReadOnly(true);
    vlayout->addWidget(title);
    vlayout->setSpacing(10);

    QLabel *namelabel = new QLabel("Full name:", addstudentpage);
    StudentNameInput = new QLineEdit(addstudentpage);
    StudentNameInput->setFocus();
    StudentNameInput->setMaximumWidth(210);
    auto *sexlabel = new QLabel("Select the Sex:");
    sexcombo = new QComboBox();
    sexcombo->addItem("--select sex--");
    sexcombo->addItem("Male");
    sexcombo->addItem("Female");
    sexcombo->addItem("Unspecified");
    sexcombo->setMaximumWidth(100);
    auto *hsexrow = new QHBoxLayout();
    hsexrow->addWidget(sexlabel);
    hsexrow->addWidget(sexcombo);
    hsexrow->addStretch();

    QLabel *upi = new QLabel("Enter UPI/ADM NO:", addstudentpage);
    StudentUpiInput = new QLineEdit(addstudentpage);
    StudentUpiInput->setMaximumWidth(90);
    QLabel *grade = new QLabel("Select the grade:", addstudentpage);
    studentgradeinput = new QComboBox(addstudentpage);
    studentgradeinput->addItem("--select grade--");
    if (grademodel->rowCount() == 0)
        LoadGrades();
    studentgradeinput->setModel(grademodel);

    auto *selective_subjects = new QLabel("If the student is doing a selective subjects, please select them below:");

    auto *hbox1 = new QHBoxLayout();
    hbox1->addWidget(namelabel);
    hbox1->addWidget(StudentNameInput);
    hbox1->addStretch();
    auto *hbox2 = new QHBoxLayout();
    hbox2->addWidget(upi);
    hbox2->addWidget(StudentUpiInput);
    hbox2->addStretch();
    auto *hbox3 = new QHBoxLayout();
    hbox3->addWidget(grade);
    hbox3->addWidget(studentgradeinput);
    hbox3->addStretch();
    vlayout->addLayout(hbox1);
    vlayout->addLayout(hsexrow);
    vlayout->addLayout(hbox2);
    vlayout->addLayout(hbox3);

    if (school_details.category == "SECONDARY")
    {
        vlayout->addWidget(selective_subjects);
        for (int i = 0; i < subjectmodel->rowCount(); ++i)
        {
            QString sub = subjectmodel->getAt(i);
            QCheckBox *check_subject = new QCheckBox(sub);
            checkbox_vector.push_back(check_subject);
            vlayout->addWidget(check_subject);
        }
    }

    QPushButton *save = new QPushButton("save", addstudentpage);
    QPushButton *back = new QPushButton("back", addstudentpage);
    auto hbox4 = new QHBoxLayout();
    hbox4->addWidget(save);
    hbox4->addWidget(back);
    vlayout->addLayout(hbox4);
    vlayout->addStretch();

    connect(save, &QPushButton::clicked, this, [this]()
            {
        auto name=StudentNameInput->text().toStdString();
        auto upi=StudentUpiInput->text().toStdString();
        auto grade=studentgradeinput->currentText().toStdString();
        std::string sex=sexcombo->currentText().toStdString();

        Sex non=Sex::Unspecified;Sex gender;
        std::vector<std::string>selected_subjects;
        for(const auto& check:checkbox_vector){
            if(check->isChecked()){
                std::string subj=check->text().toStdString();
                selected_subjects.push_back(subj);
                check->setChecked(false);
            }
        }
        if(school_details.category=="SECONDARY"&&selected_subjects.empty()){
            auto reply=QMessageBox::question(this,"Subject not selected","No subject selected, do you want to proceed?",
            QMessageBox::Yes|QMessageBox::No);
            if(reply==QMessageBox::No){
                return;
            }
        }
        if(sex.empty()||sex=="--select sex--"){
            QMessageBox::warning(this,"incomplete","Sex field is required!");
            return;
        }
        if(name.empty()||upi.empty()||grade.empty()||grade=="--select grade--"){
            QMessageBox::warning(this,"incomplete","All fields are required!");
            return;
        }
        if(Sex_Parse(sex,&non))gender=std::move(non);

        QFuture<void>future=QtConcurrent::run([this,name,gender,upi,selected_subjects,grade](){
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string s_id=currentUser.school_id.toStdString();
                std::string reply=client.AddStudent(name,gender,upi,grade,s_id,user);
                QMetaObject::invokeMethod(this,[this,reply=QString::fromStdString(reply),selected_subjects,upi,s_id](){
                    QMessageBox::information(this,"Saved!",reply);
                    if(school_details.category=="SECONDARY"){
                        if(!selected_subjects.empty()){
                            AddSubjectsToStudent(selected_subjects,upi,s_id);
                        }
                    }
                    LoadStudents();
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(e.what())](){
                    if(msg.contains("Connection timed out")||msg.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }
                    QMessageBox::critical(this,"Error",msg);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(e.what())](){
                    QMessageBox::critical(this,"Error ",msg);
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::critical(this,"Error","An unknown error occurred while adding the student.");
                 },Qt::QueuedConnection);
            }
        });
        QFutureWatcher<void>* watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return;
                StudentNameInput->clear();
                StudentUpiInput->clear();
                studentgradeinput->setCurrentIndex(0);
                sexcombo->setCurrentIndex(0);
            
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });
    connect(back, &QPushButton::clicked, this, [this]()
            {
        if(StudentNameInput)StudentNameInput->clear();
        if(StudentUpiInput)StudentUpiInput->clear();
        if(studentgradeinput)studentgradeinput->setCurrentIndex(0);
        sexcombo->setCurrentIndex(0);
        stack->setCurrentWidget(studentpage); });
}
void SchoolApp::AddSubjectsToStudent(const std::vector<std::string> &subjects, const std::string &upi, const std::string &school_id)
{
    QFuture<void> future = QtConcurrent::run([this, upi, subjects, school_id]
                                             {
         try
            {
            std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
            auto response = client.AddSubjects_to_Student(subjects, upi, school_id, user);
            QMetaObject::invokeMethod(this, [this, response]()
                                                                               {
            LoadStudents();
           QMessageBox::information(this,"Subjects added",QString::fromStdString(response)); });
            }
        catch (const std::runtime_error &e)
        {
        QMetaObject::invokeMethod(this, [this, msg = QString::fromStdString(e.what())]()
        { 
            if(msg.contains("Connection timed out")||msg.contains("failed to connect")){
                QMessageBox::critical(this, "Error", "Failed to connect. Please check your internet connection and try again.");
            } else {
                QMessageBox::critical(this, "Error", msg);
            }
        }, Qt::QueuedConnection);
        }
        catch (const std::exception &e)
        {
        QMetaObject::invokeMethod(this, [this, msg = QString::fromStdString(e.what())]()
        { QMessageBox::critical(this, "Error ", msg); }, Qt::QueuedConnection);
        }
        catch (...)
        {
        QMetaObject::invokeMethod(this, [this](){
        QMessageBox::critical(this, "Error", "An unknown error occurred while adding the student."); }, Qt::QueuedConnection);
        } });
    QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
    QPointer<QFutureWatcher<void>> safewatcher(watcher);
    connect(watcher, &QFutureWatcher<void>::finished, this, [this, safewatcher]()
            {
        if(!safewatcher)return;
        safewatcher->deleteLater(); });
    watcher->setFuture(future);
}
void SchoolApp::buildChangeSubjectPage()
{
    changesubjectpage = new QWidget();

    changesubjectpage->setStyleSheet(setpagestyle());
    QVBoxLayout *vlayout = new QVBoxLayout(changesubjectpage);
    QHBoxLayout *hbox = new QHBoxLayout();
    auto *title = new QPlainTextEdit("Enter the upi/adm no of the learner.", changesubjectpage);
    title->setFont(QFont("Times", 16));
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    QLabel *upilabel = new QLabel("UPI/ADM NO:", changesubjectpage);
    r_student_upi_input = new QLineEdit(changesubjectpage);
    r_student_upi_input->setFocus();
    hbox->addWidget(upilabel);
    hbox->addWidget(r_student_upi_input);
    QPushButton *searchbtn = new QPushButton("search");
    hbox->addWidget(searchbtn);
    hbox->addStretch();
    vlayout->addWidget(title);
    vlayout->addLayout(hbox);

    QLabel *namelabel = new QLabel("Name:");
    QLineEdit *nameedit = new QLineEdit();
    nameedit->setReadOnly(true);
    auto namehbox = new QHBoxLayout();
    namehbox->addWidget(namelabel);
    namehbox->addWidget(nameedit);
    namehbox->addStretch();

    QLabel *gradelabel = new QLabel("GRADE:");
    QLineEdit *gradeedit = new QLineEdit();
    gradeedit->setReadOnly(true);
    auto gradehbox = new QHBoxLayout();
    gradehbox->addWidget(gradelabel);
    gradehbox->addWidget(gradeedit);
    gradehbox->addStretch();
    vlayout->addLayout(namehbox);
    vlayout->addLayout(gradehbox);

    QString studetext;
    if (isAdmin())
    {
        studetext = "Learner's subjects. To delete/remove  any, select and click delete button";
    }
    else
    {
        studetext = "Learner's Subjects";
    }
    auto *studentsubjects = new QPlainTextEdit(studetext);
    studentsubjects->setMaximumHeight(50);
    vlayout->addWidget(studentsubjects);
    auto *addtext = new QPlainTextEdit("To add subject, select the list below and click add button");

    auto runSearch = [this, gradeedit, vlayout, nameedit, addtext]()
    {
        std::string upi = r_student_upi_input->text().trimmed().toStdString();
        if (upi.empty())
        {
            QMessageBox::warning(this, "input", "Please input the adm no/upi.");
            return;
        }
        if (studentlist->rowCount() <= 0)
        {
            QMessageBox::warning(this, "students", "No students found in the system.");
            return;
        }
        auto student = studentlist->GetStudentByAdmn(upi);
        if (!student)
        {
            QMessageBox::warning(this, "Not found", "No student found with that adm/upi no.");
            return;
        }
        std::string grade = student->grade();
        gradeedit->setText(QString::fromStdString(grade));
        nameedit->setText(QString::fromStdString(student->name()));
        for (auto *cb : checksubjectvec)
        {
            vlayout->removeWidget(cb);
            delete cb;
        }

        int index = vlayout->indexOf(addtext);
        checksubjectvec.clear();
        for (const auto &item : student->subjects())
        {
            QCheckBox *checksubject = new QCheckBox(QString::fromStdString(item));
            vlayout->insertWidget(vlayout->count() - index, checksubject);
            checksubjectvec.push_back(checksubject);
        }
    };
    connect(searchbtn, &QPushButton::clicked, this, runSearch);

    QPushButton *remove = new QPushButton("delete", changesubjectpage);
    QLabel *rmvlabel = new QLabel("Click delete button to remove selected subject(s)");
    auto *rmovehbox = new QHBoxLayout();

    rmovehbox->addWidget(rmvlabel);
    rmovehbox->addWidget(remove);
    rmovehbox->addStretch();
    vlayout->addLayout(rmovehbox);

    addtext->setMaximumHeight(50);
    QPushButton *addbtn = new QPushButton("add");
    QComboBox *addsubjectcombo = new QComboBox();
    addsubjectcombo->setCurrentIndex(0);
    addsubjectcombo->addItem("--select--");
    auto *subjlabel = new QLabel("Select subject to add to the student");
    auto *addhbox = new QHBoxLayout();

    if (!isAdmin())
    {
        rmvlabel->setVisible(false);
        remove->setVisible(false);
        addbtn->setVisible(false);
        addtext->setVisible(false);
        addsubjectcombo->setVisible(false);
        subjlabel->setVisible(false);
    }

    addhbox->addWidget(subjlabel);
    addhbox->addWidget(addsubjectcombo);
    addhbox->addWidget(addbtn);
    addhbox->addStretch();

    vlayout->addWidget(addtext);
    vlayout->addLayout(addhbox);

    if (grademodel->rowCount() == 0)
        LoadGrades();
    connect(gradeedit, &QLineEdit::textChanged, this, [this, addsubjectcombo](const QString &text)
            {
        int index=grademodel->getGradeByName(text.toStdString());
        if(index<0)return;
        const Return_Grade& c_grade=grademodel->getGradeAt(index);
        addsubjectcombo->clear();
        addsubjectcombo->addItem("--select--");
        for(const auto& subj:c_grade.subjects()){
            addsubjectcombo->addItem(QString::fromStdString(subj.subject()));
        } });
    vlayout->addStretch();

    QPushButton *back = new QPushButton("back", changesubjectpage);
    vlayout->addWidget(back);
    vlayout->addStretch();

    connect(addbtn, &QPushButton::clicked, this, [this, addsubjectcombo, runSearch]()
            {
        if(!isAdmin())return;
        auto subject=addsubjectcombo->currentText();
        addsubjectcombo->setCurrentIndex(0);
        if(subject.isEmpty()||subject.contains("select")){
            QMessageBox::warning(this,"Selection","No subject selected!");
            return;
        }
        std::vector<std::string>subjvec{subject.toStdString()};
        auto upi=r_student_upi_input->text().trimmed().toStdString();
        if(upi.empty()){
            QMessageBox::warning(this,"adm","Adm/upi is missing!");
            return;   
        }
        std::string s_id=currentUser.school_id.toStdString();
        AddSubjectsToStudent(subjvec,upi,s_id);
        runSearch(); });
    connect(back, &QPushButton::clicked, this, [this, gradeedit, nameedit]()
            {
        if(r_student_upi_input)r_student_upi_input->clear();
        stack->setCurrentWidget(studentpage);
        if(gradeedit)gradeedit->clear();
        if(nameedit)nameedit->clear(); });
    connect(remove, &QPushButton::clicked, this, [this, remove, runSearch]()
            {
        if(!isAdmin())return;
        remove->setEnabled(false);
        auto upi=r_student_upi_input->text().trimmed().toStdString();
        if(upi.empty()){
            QMessageBox::warning(this,"field required","Please enter the upi/adm number!");
            remove->setEnabled(true);
            return;
        }
        if(checksubjectvec.empty()){
            QMessageBox::warning(this,"request","Learner has no subjects available!");
            remove->setEnabled(true);
            return;
        }
        std::vector<std::string>subjectsToRemove;
        for(const auto& item:checksubjectvec){
            if(item->isChecked()){
                subjectsToRemove.push_back(item->text().toStdString());
            }
        }
        if(subjectsToRemove.empty()){
             QMessageBox::warning(this,"failed","No subject selected");
            remove->setEnabled(true);
            return;
        }
        QFuture<void>future=QtConcurrent::run([this,upi,remove,runSearch,sub=std::move(subjectsToRemove)]()mutable{
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string s_id=currentUser.school_id.toStdString();
                auto reply=client.DeleteStudentSubject(user,upi,s_id,std::move(sub));
                QMetaObject::invokeMethod(this,[this,reply,remove,runSearch](){
                    LoadStudents();
                    QMessageBox::information(this,"deleted",QString::fromStdString(reply));
                    runSearch(); 
                    remove->setEnabled(true);       
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    } else {
                        QMessageBox::critical(this,"error",e);
                    }
                },Qt::QueuedConnection);
                
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e](){
                    auto msg=std::string(e.what());
                    QMessageBox::critical(this,"error",QString::fromStdString(msg));
                },Qt::QueuedConnection);
            }
        });
        QFutureWatcher<void>* watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return;
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });
}
void SchoolApp::buildSearchStudentPage()
{
    searchstudentpage = new QWidget();

    editStudentPage = new QWidget();
    editStudentPage->setStyleSheet(setpagestyle());

    searchstudentpage->setStyleSheet(setpagestyle());
    auto *title = new QPlainTextEdit("Search student by UPI/ADM:", searchstudentpage);
    title->setFont(QFont("Times", 16));
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    QVBoxLayout *vlayout = new QVBoxLayout(searchstudentpage);
    QLabel *upilabel = new QLabel("Enter UPI/ADM:", searchstudentpage);
    s_student_upi = new QLineEdit(searchstudentpage);
    s_student_upi->setMaximumWidth(60);
    QHBoxLayout *hbox = new QHBoxLayout();
    hbox->addWidget(upilabel);
    hbox->addWidget(s_student_upi);
    hbox->addStretch();
    vlayout->addWidget(title);
    vlayout->addLayout(hbox);

    QPushButton *search = new QPushButton("search", searchstudentpage);
    QPushButton *back = new QPushButton("back", searchstudentpage);
    QHBoxLayout *hbox1 = new QHBoxLayout();
    hbox1->addWidget(search);
    hbox1->addWidget(back);

    studentTable = new QTableView(searchstudentpage);
    if (isAdmin())
    {
        studentModel = new QStandardItemModel(0, 5, studentTable);
    }
    else
    {
        studentModel = new QStandardItemModel(0, 4, studentTable);
        studentTable->setEnabled(false);
    }

    studentModel->setHeaderData(0, Qt::Horizontal, "UPI NO");
    studentModel->setHeaderData(1, Qt::Horizontal, "Name");
    studentModel->setHeaderData(2, Qt::Horizontal, "Sex");
    studentModel->setHeaderData(3, Qt::Horizontal, "Grade");
    if (isAdmin())
    {
        studentModel->setHeaderData(4, Qt::Horizontal, "Action");
    }

    studentTable->setModel(studentModel);
    studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    studentTable->horizontalHeader()->setStretchLastSection(true);

    vlayout->addWidget(studentTable);
    vlayout->addLayout(hbox1);
    vlayout->addStretch();

    connect(back, &QPushButton::clicked, this, [this]()
            {
        if(s_student_upi)s_student_upi->clear();
        stack->setCurrentWidget(studentpage);
        studentModel->removeRows(0, studentModel->rowCount()); });
    connect(studentTable, &QTableView::clicked, this, [this](const QModelIndex &index)
            {
        if(isAdmin()&&index.column()==4){
            QString upi=studentModel->item(index.row(),0)->text();
            buildEditStudentPage(upi.toStdString());
            stack->setCurrentWidget(editStudentPage);
        }
        if(s_student_upi)s_student_upi->clear(); });
    connect(search, &QPushButton::clicked, this, [this, vlayout]()
            {
        studentModel->removeRows(0, studentModel->rowCount()); 
        auto upi=s_student_upi->text().trimmed().toStdString();
        if(upi.empty()){
            QMessageBox::warning(this,"field required","Please key in the upi no:");
            return;
        }
        std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
        std::string s_id=currentUser.school_id.toStdString();
        bool found=false;
        if(studentlist->rowCount()<=0){
            LoadStudents();
    }
        auto it=studentlist->GetStudentByAdmn(upi);
        if(it){
            found=true;
            QList<QStandardItem*>row;
            row<<new QStandardItem(QString::fromStdString(it->upi_no()))
            <<new QStandardItem(QString::fromStdString(it->name()))
            <<new QStandardItem(QString::fromStdString(Sex_Name(it->gender())))
            <<new QStandardItem(QString::fromStdString(it->grade()));
            if(isAdmin()){
                row<<new QStandardItem("update");
            }
            studentModel->appendRow(row);
        }
        if(!found){
            QMessageBox::information(this,"not found","student with adm: "+QString::fromStdString(upi)+" not found in the system");
        } });
}
void SchoolApp::buildEditStudentPage(const std::string &adm)
{

    auto student = studentlist->GetStudentByAdmn(adm);
    if (!student)
    {
        QMessageBox::warning(this, "Not found", "Student by admin " + QString::fromStdString(adm));
        return;
    }
    if (editStudentPage->layout())
    {
        QLayout *oldLayout = editStudentPage->layout();
        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr)
        {
            if (item->widget())
            {
                delete item->widget();
            }
            delete item;
        }
        delete oldLayout;
    }
    s_vboxlayout = new QVBoxLayout(editStudentPage);
    auto *text = new QPlainTextEdit("You can edit the learner's details here:");
    text->setMaximumHeight(60);
    text->setReadOnly(true);
    s_vboxlayout->addWidget(text);

    QLabel *namelabel = new QLabel("Name:");

    // Old Names
    QString oldname = QString::fromStdString(student->name());
    QString oldgrade = QString::fromStdString(student->grade());
    QString oldgender = QString::fromStdString(School::Sex_Name(student->gender()));
    QString oldadmn = QString::fromStdString(student->upi_no());

    QLineEdit *nameedit = new QLineEdit(oldname);
    auto *hbox = new QHBoxLayout();
    hbox->addWidget(namelabel);
    hbox->addWidget(nameedit);
    hbox->addStretch();

    QLabel *admlabel = new QLabel("Adm No:");
    QLineEdit *admedit = new QLineEdit(oldadmn);
    admedit->setReadOnly(true);
    admedit->setMaximumWidth(70);
    auto hbox1 = new QHBoxLayout();
    hbox1->addWidget(admlabel);
    hbox1->addWidget(admedit);
    hbox1->addStretch();

    QLabel *gndlabel = new QLabel("Gender:");
    QComboBox *gndercombo = new QComboBox();
    gndercombo->addItems({QString::fromStdString(School::Sex_Name(School::Sex::Male)), QString::fromStdString(School::Sex_Name(School::Sex::Female)),
                          QString::fromStdString(School::Sex_Name(School::Sex::Unspecified))});
    gndercombo->setCurrentText(oldgender);
    auto *hbox2 = new QHBoxLayout();
    hbox2->addWidget(gndlabel);
    hbox2->addWidget(gndercombo);
    hbox2->addStretch();

    QLabel *grdlabel = new QLabel("Class:");
    QLineEdit *grdedit = new QLineEdit(oldgrade);
    auto *hbox3 = new QHBoxLayout();
    hbox3->addWidget(grdlabel);
    hbox3->addWidget(grdedit);
    hbox3->addStretch();

    s_vboxlayout->addLayout(hbox);
    s_vboxlayout->addLayout(hbox1);
    s_vboxlayout->addLayout(hbox2);
    s_vboxlayout->addLayout(hbox3);

    QPushButton *savebtn = new QPushButton("save changes");
    savebtn->setEnabled(false);
    QPushButton *backbtn = new QPushButton("back");
    QPushButton *deletebtn = new QPushButton("Delete the student");
    auto *hbox4 = new QHBoxLayout();
    hbox4->addWidget(savebtn);
    hbox4->addWidget(backbtn);
    hbox4->addWidget(deletebtn);
    s_vboxlayout->addLayout(hbox4);
    s_vboxlayout->addStretch();

    connect(nameedit, &QLineEdit::textChanged, this, [this, oldname, nameedit, savebtn]()
            {
        if(nameedit->text().trimmed()!=oldname)savebtn->setEnabled(true); });
    connect(grdedit, &QLineEdit::textChanged, this, [this, oldgrade, savebtn, grdedit]()
            {
        if(grdedit->text().trimmed()!=oldgrade){savebtn->setEnabled(true);} });
    connect(gndercombo, &QComboBox::currentTextChanged, this, [this, gndercombo, oldgender, savebtn]
            {
        if(gndercombo->currentText()!=oldgender)savebtn->setEnabled(true); });

    connect(deletebtn, &QPushButton::clicked, this, [this, oldname, oldadmn, nameedit, grdedit, gndercombo, admedit]()
            {
                auto reply = QMessageBox::question(this, "delete", "Do you want to delete " + oldname + "?",
                                                   QMessageBox::Yes | QMessageBox::No);
                if (reply == QMessageBox::No)
                    return;
                QFuture<void> future = QtConcurrent::run([this, oldadmn, nameedit, grdedit, gndercombo, admedit]()
                                                         {
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string s_id=currentUser.school_id.toStdString();
                auto reply=client.RemoveStudent(oldadmn.toStdString(),s_id,user);
                QMetaObject::invokeMethod(this,[this,reply,nameedit,grdedit,gndercombo,admedit](){
                    if(reply){
                            QMessageBox::information(this,"deleted","Student deleted successfully!");
                        }else{
                            QMessageBox::warning(this,"failed","could not deleted the student.");
                    }
                    if(nameedit)nameedit->clear();
                    if(admedit)admedit->clear();
                    if(grdedit)grdedit->clear();
                    gndercombo->setCurrentIndex(0);
                    LoadStudents();
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    } else {
                        QMessageBox::critical(this,"error",e);
                    }
                },Qt::QueuedConnection);
                
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e](){
                    auto msg=std::string(e.what());
                    QMessageBox::critical(this,"error",QString::fromStdString(msg));
                },Qt::QueuedConnection);
            } });
                QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
                QPointer<QFutureWatcher<void>> safewatcher(watcher);
                connect(watcher, &QFutureWatcher<void>::finished, this, [this, safewatcher]()
                        {
            if(!safewatcher)return;
            safewatcher->deleteLater(); });
                watcher->setFuture(future); });
    connect(backbtn, &QPushButton::clicked, this, [this, nameedit, admedit, grdedit, gndercombo]()
            {
                if (nameedit)
                    nameedit->clear();
                if (admedit)
                    admedit->clear();
                if (grdedit)
                    grdedit->clear();
                gndercombo->setCurrentIndex(0);
                stack->setCurrentWidget(searchstudentpage);
                // clearlayout(vboxlayout);
            });
    connect(savebtn, &QPushButton::clicked, this, [this, nameedit, oldadmn, grdedit, gndercombo, admedit]()
            {
        std::string student_name=nameedit->text().trimmed().toStdString();
        std::string adm=oldadmn.toStdString();
        std::string grade=grdedit->text().trimmed().toStdString();
        std::string sex=gndercombo->currentText().trimmed().toStdString();

        QFuture<void>future=QtConcurrent::run([this,student_name,adm,grade,sex](){
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string school_id=currentUser.school_id.toStdString();
                School::Student stude;
                stude.set_name(student_name);
                stude.set_upi_no(adm);
                stude.set_grade(grade);
                
                School::Sex gender;
                if(School::Sex_Parse(sex,&gender)){
                    stude.set_gender(gender);
                }
                std::string response=client.EditStudentDetails(stude,school_id,user);
                QMetaObject::invokeMethod(this,[this,response](){
                    QMessageBox::information(this,"saving",QString::fromStdString(response));
                    LoadStudents();
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    } else {
                        QMessageBox::critical(this,"error",e);
                    }
                },Qt::QueuedConnection);
            }
            catch(...){
                 QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::critical(this,"Error","Unexpected error occured!");
                },Qt::QueuedConnection);
            }
        });
        QFutureWatcher<void>*watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher,nameedit,grdedit,gndercombo,admedit](){
            if(!safewatcher)return;
                if(nameedit)nameedit->clear();
                if(admedit)admedit->clear();
                if(grdedit)grdedit->clear();
                gndercombo->setCurrentIndex(0);
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });
}
bool SchoolApp::isAdmin()
{
    if (currentUser.role == "ADMIN" || currentUser.role == "PRINCIPAL" || currentUser.role == "HOI" || currentUser.role == "DEVELOPER")
        return true;
    return false;
}
void SchoolApp::onStudentClicked()
{
    stack->setCurrentWidget(studentpage);
}
void SchoolApp::SearchStudentClicked()
{
    stack->setCurrentWidget(searchstudentpage);
}
void SchoolApp::AddStudentClicked()
{
    if (!isAdmin())
        return;
    stack->setCurrentWidget(addstudentpage);
}
void SchoolApp::ChangeSubjectClicked()
{
    stack->setCurrentWidget(changesubjectpage);
}

void SchoolApp::SetupGradePage()
{
    gradepage = new QWidget(this);
    gradepage->setStyleSheet(setpagestyle());
    QVBoxLayout *vlayout = new QVBoxLayout(gradepage);
    auto *title = new QPlainTextEdit("grades management", gradepage);
    title->setFont(QFont("Times", 17));
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    buildcreategradepage();
    buildviewgradespage();
    buildupdategradepage();
    buildreportformpage();
    buildClassListPage();

    stack->addWidget(addgradepage);
    stack->addWidget(viewgradepage);
    stack->addWidget(updategradepage);
    stack->addWidget(reportformpage);
    stack->addWidget(classlistpage);

    auto addbtn = new QPushButton("Create grade", gradepage);
    auto viewbtn = new QPushButton("View grades", gradepage);
    auto classlistbtn = new QPushButton("Learners' List", gradepage);
    // viewbtn->setMaximumWidth(170);
    auto updatebtn = new QPushButton("Update", gradepage);
    auto backbtn = new QPushButton("back", gradepage);
    auto hbox = new QHBoxLayout();

    auto hbox1 = new QHBoxLayout();
    hbox1->addWidget(viewbtn);
    hbox1->addWidget(classlistbtn);

    hbox->addWidget(addbtn);
    hbox->addWidget(updatebtn);
    vlayout->addWidget(title);
    vlayout->addLayout(hbox);
    vlayout->addLayout(hbox1);
    vlayout->addWidget(backbtn);
    vlayout->addStretch();

    if (!isAdmin())
    {
        updatebtn->setEnabled(false);
        updatebtn->setVisible(false);
        addbtn->setEnabled(false);
        addbtn->setVisible(false);
    }

    connect(backbtn, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(homepage); });
    connect(addbtn, &QPushButton::clicked, this, &SchoolApp::onCreateGradeClicked);
    connect(viewbtn, &QPushButton::clicked, this, &SchoolApp::onViewGradesClicked);
    connect(updatebtn, &QPushButton::clicked, this, &SchoolApp::onUpdateGradeClicked);
    connect(classlistbtn, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(classlistpage); });
}
void SchoolApp::buildClassListpdf(const QString &filepath, const QString &grade_name, const School::StudentList &studentlist)
{
    QPdfWriter writer(filepath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    QPainter painter(&writer);

    int pageWidth = writer.width();
    int y = 200;
    int x = 250;
    int lineHeight = 350;
    int pageNumber = 1;
    int blank = pageWidth - x * 2 - 4300;
    painter.setFont(QFont("Times", 12, QFont::Bold));
    painter.drawText(pageWidth / 2, y, grade_name + " Learners' List");

    // Draw table headers
    y += 70;
    painter.setFont(QFont("Times", 12, QFont::Bold));

    painter.drawRect(x, y, 400, lineHeight);
    painter.drawRect(x + 400, y, 500, lineHeight);
    painter.drawRect(x + 900, y, 3000, lineHeight);
    painter.drawRect(x + 3900, y, 400, lineHeight);
    painter.drawRect(x + 4300, y, blank, lineHeight);

    painter.drawText(QRect(x, y, 400, lineHeight), Qt::AlignCenter, "No.");
    painter.drawText(QRect(x + 400, y, 500, lineHeight), Qt::AlignCenter, "Adm");
    painter.drawText(QRect(x + 900, y, 3000, lineHeight), Qt::AlignLeft, "Name");
    painter.drawText(QRect(x + 3900, y, 400, lineHeight), Qt::AlignCenter, "Sex");
    painter.drawText(QRect(x + 4300, y, blank, lineHeight), Qt::AlignCenter, "");
    // Draw columns and rows for students data

    y += lineHeight;
    int count = 1;
    for (const auto &learner : studentlist.students())
    {
        if (y + lineHeight > (writer.height() - 200))
        {
            // draw footer
            painter.setFont(QFont("Times", 10));
            painter.drawText(QRect(0, writer.height() - 200, writer.width(), 200), Qt::AlignCenter, QString("Page %1").arg(pageNumber));

            writer.newPage();
            pageNumber++;
            y = 200;
            painter.setFont(QFont("Times", 12, QFont::Bold));
            painter.drawText(pageWidth / 2, y, grade_name + " Learners' List");
            y += 70;

            painter.drawRect(x, y, 400, lineHeight);
            painter.drawRect(x + 400, y, 500, lineHeight);
            painter.drawRect(x + 900, y, 3000, lineHeight);
            painter.drawRect(x + 3900, y, 400, lineHeight);
            painter.drawRect(x + 4300, y, blank, lineHeight);

            painter.drawText(QRect(x, y, 400, lineHeight), Qt::AlignCenter, "No.");
            painter.drawText(QRect(x + 400, y, 500, lineHeight), Qt::AlignCenter, "Adm");
            painter.drawText(QRect(x + 900, y, 3000, lineHeight), Qt::AlignLeft, "Name");
            painter.drawText(QRect(x + 3900, y, 400, lineHeight), Qt::AlignCenter, "Sex");
            painter.drawText(QRect(x + 4300, y, blank, lineHeight), Qt::AlignCenter, "");
            y += lineHeight;
        }
        painter.setFont(QFont("Times", 11));
        painter.drawRect(x, y, 400, lineHeight);
        painter.drawRect(x + 400, y, 500, lineHeight);
        painter.drawRect(x + 900, y, 3000, lineHeight);
        painter.drawRect(x + 3900, y, 400, lineHeight);
        painter.drawRect(x + 4300, y, blank, lineHeight);

        painter.drawText(QRect(x, y, 400, lineHeight), Qt::AlignCenter, QString::number(count++));
        painter.drawText(QRect(x + 400, y, 500, lineHeight), Qt::AlignCenter, QString::fromStdString(learner.upi_no()));
        // Enable name wrapping if it's too long
        painter.drawText(QRect(x + 950, y, 3000, lineHeight), Qt::AlignLeft | Qt::TextWordWrap, QString::fromStdString(learner.name()));
        QString sex = (learner.gender() == School::Sex::Male) ? "M" : "F";
        painter.drawText(QRect(x + 3900, y, 400, lineHeight), Qt::AlignCenter, sex);
        painter.drawText(QRect(x + 4300, y, blank, lineHeight), Qt::AlignCenter, "");
        y += lineHeight;
    }
    painter.setFont(QFont("Times", 10));
    painter.drawText(QRect(0, writer.height() - 200, writer.width(), 200), Qt::AlignCenter, QString("Page %1").arg(pageNumber));

    painter.end();
}
void SchoolApp::buildClassListPage()
{
    classlistpage = new QWidget();
    classlistpage->setStyleSheet(setpagestyle());
    auto *vlayout = new QVBoxLayout(classlistpage);
    auto *title = new QPlainTextEdit(" Select the grade to download the list of learners", classlistpage);
    title->setFont(QFont("Times", 14));
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    auto *gradelabel = new QLabel("Grade:");
    auto *gradecombo = new QComboBox();
    gradecombo->addItem("--select--");
    for (int i = 0; i < grademodel->rowCount(); ++i)
    {
        gradecombo->addItem(QString::fromStdString(grademodel->getGradeAt(i).name()));
    }
    auto *gradehbox = new QHBoxLayout();
    gradehbox->addWidget(gradelabel);
    gradehbox->addWidget(gradecombo);
    gradehbox->addStretch();
    auto *downloadbtn = new QPushButton("Download");
    auto *backbtn = new QPushButton("back");
    auto *btnhbox = new QHBoxLayout();
    btnhbox->addWidget(downloadbtn);
    btnhbox->addWidget(backbtn);
    btnhbox->addStretch();

    vlayout->addWidget(title);
    vlayout->addLayout(gradehbox);
    vlayout->addLayout(btnhbox);
    vlayout->addStretch();

    connect(backbtn, &QPushButton::clicked, this, [this, gradecombo]()
            {
        gradecombo->setCurrentIndex(0);
        stack->setCurrentWidget(gradepage); });
    connect(downloadbtn, &QPushButton::clicked, this, [this, gradecombo]()
            {
                QString grade_name = gradecombo->currentText();
                if (grade_name.contains("select") || grade_name.isEmpty())
                {
                    QMessageBox::warning(this, "Selection", "Please select a grade!");
                    return;
                }
                // Load Students from database
                // playing GUI waiting spinner
                QProgressDialog *progress = new QProgressDialog("Generating list...", QString(), 0, 0, this);
                progress->setWindowTitle("Please wait");
                progress->setWindowModality(Qt::ApplicationModal);
                progress->setCancelButton(nullptr);
                progress->setMinimumDuration(0);
                progress->show();

                [[maybe_unused]] QFuture<void> future = QtConcurrent::run([=]()
                                                                          {
            try{
                std::string s_id=currentUser.school_id.toStdString();
                std::string g_name=grade_name.toStdString();
                auto user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                auto studentlist=client.FetchStudentsByGrade(g_name, s_id, user);
                QString name=grade_name+"_learners_list.pdf";
                auto filepath=reportpdfpath(name);
                buildClassListpdf(filepath,grade_name,studentlist);
                QMetaObject::invokeMethod(this,[=,this](){
                    progress->close();
                    progress->deleteLater();
                    QMessageBox::information(this,"success","Learners' list downloaded successfully!");
                    return;
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& err){
                QMetaObject::invokeMethod(this,[=,this](){
                    QString e=QString::fromStdString(err.what());
                    progress->close();
                    progress->deleteLater();
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Server Error","Server is currently unavailable. Please try again later.");
                    }
                    else {
                        QMessageBox::critical(this,"error",e);
                    }
                },Qt::QueuedConnection);
                
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[=,this](){
                    auto msg=std::string(e.what());
                    progress->close();
                    progress->deleteLater();
                    QMessageBox::critical(this,"error",QString::fromStdString(msg));
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[=,this](){
                    progress->close();
                    progress->deleteLater();
                    QMessageBox::critical(this,"Error","Unexpected error occured!");
                },Qt::QueuedConnection);
            } }); });
}

void SchoolApp::buildcreategradepage()
{
    addgradepage = new QWidget();

    addgradepage->setStyleSheet(setpagestyle());
    auto *vlayout = new QVBoxLayout(addgradepage);
    auto *title = new QPlainTextEdit("Enter the details below:", addgradepage);
    title->setFont(QFont("Times", 14));
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    auto *gname_label = new QLabel("Grade Name", addgradepage);
    gnameinput = new QLineEdit();
    gnameinput->setFocus();
    auto *grt_code = new QLabel("Class teacher code", addgradepage);
    gtcodeinput = new QLineEdit();
    gtcodeinput->setMaximumWidth(60);
    gtcodeinput->setValidator(new QIntValidator(1, 1000, gtcodeinput));

    auto *grdlevel = new QLabel("Select the grade level:");
    auto *combolevel = new QComboBox();
    combolevel->addItems({"--select--", QString::fromStdString(School::Category_Name(School::Category::PRIMARY)),
                          QString::fromStdString(School::Category_Name(School::Category::JUNIOR))});
    combolevel->setCurrentIndex(0);
    auto hboxlevel = new QHBoxLayout();
    hboxlevel->addWidget(grdlevel);
    hboxlevel->addWidget(combolevel);
    hboxlevel->addStretch();

    auto *sublabel = new QLabel("Select the learning areas done:", addgradepage);
    sublistview = new QListView(addgradepage);
    sublistview->setMinimumHeight(200);

    auto hbox = new QHBoxLayout();
    hbox->addWidget(gname_label);
    hbox->addWidget(gnameinput);
    hbox->addStretch();
    auto hbox1 = new QHBoxLayout();
    hbox1->addWidget(grt_code);
    hbox1->addWidget(gtcodeinput);
    hbox1->addStretch();

    vlayout->addWidget(title);
    vlayout->addLayout(hbox);
    vlayout->addLayout(hbox1);
    if (school_details.category != "SECONDARY")
    {
        vlayout->addLayout(hboxlevel);
    }
    vlayout->addWidget(sublabel);
    vlayout->addWidget(sublistview);

    auto *savebtn = new QPushButton("save", addgradepage);
    auto *backbtn = new QPushButton("back", addgradepage);
    auto hbox2 = new QHBoxLayout();
    hbox2->addWidget(savebtn);
    hbox2->addWidget(backbtn);
    vlayout->addLayout(hbox2);
    vlayout->addStretch();
    sublistview->setModel(subjectmodel);
    sublistview->setSelectionMode(QAbstractItemView::MultiSelection);

    connect(backbtn, &QPushButton::clicked, this, [this, combolevel]()
            {
        if(gtcodeinput)gtcodeinput->clear();
        if(gnameinput)gnameinput->clear();
        sublistview->clearSelection();
        stack->setCurrentWidget(gradepage);
        combolevel->setCurrentIndex(0); });
    connect(savebtn, &QPushButton::clicked, this, [this, combolevel]()
            {
        auto grade_name=gnameinput->text().trimmed().toStdString();
        int t_code=gtcodeinput->text().toInt();
        QString grdlevel=combolevel->currentText();
        if(school_details.category=="JUNIOR"&&grdlevel=="--select--"){
            QMessageBox::warning(this,"Grade level","Grade level field is needed!");
            return;
        }
        QModelIndexList selected=sublistview->selectionModel()->selectedIndexes();
        
        if(grade_name.empty()||t_code<=0||selected.isEmpty()){
            QMessageBox::warning(this,"Fields required","Grade name and class teacher's code are required");
            return;
        }
        if(selected.isEmpty()){
            QMessageBox::warning(this,"Fields required","Please select the learning areas done by the grade");
            return;
        }
        std::vector<std::pair<int,std::string>> l_areas;
        for(const QModelIndex& index:selected){
            int subject_code=index.data(Qt::UserRole).toInt();
            std::string sub=subjectmodel->getAt(index.row()).trimmed().toStdString();
            l_areas.emplace_back(subject_code,sub);
        }
        Grade grade;
        grade.set_name(grade_name);
        grade.set_grade_teacher_code(t_code);
        if(school_details.category=="SECONDARY"){
            grdlevel="SECONDARY";
        }
        
        QFuture<void>future=QtConcurrent::run([this,grade,l_areas=std::move(l_areas),level=grdlevel.toStdString()](){
            try{
                std::string s_id=currentUser.school_id.toStdString();
                std::string reply=client.AddGrade(grade,l_areas,s_id,level);
                QMetaObject::invokeMethod(this,[this,reply=QString::fromStdString(reply)](){
                    QMessageBox::information(this,"Added",reply);
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(e.what())](){
                    if(msg.contains("Connection timed out")||msg.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(msg.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    }
                    else {
                    QMessageBox::critical(this,"error",msg);
                    }
                },Qt::QueuedConnection);
                
            }
            catch(const std::exception& e){
                auto msg=std::string(e.what());
                QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(msg)](){
                    QMessageBox::critical(this,"error",msg);
                },Qt::QueuedConnection);
                
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::critical(this,"error","An unknown error occurred while adding the grade.");
                },Qt::QueuedConnection);
            }
            
        });
        QFutureWatcher<void>*watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return;
                gtcodeinput->clear();
                gnameinput->clear();
                LoadGrades();
                sublistview->clearSelection();
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });
}

void SchoolApp::buildviewgradespage()
{
    viewgradepage = new QWidget();
    viewgradepage->setStyleSheet(setpagestyle());

    auto *title = new QPlainTextEdit("List of registered grades", viewgradepage);
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    QVBoxLayout *vlayout = new QVBoxLayout(viewgradepage);
    vlayout->addWidget(title);
    QListView *gradelist = new QListView();
    gradelist->setMaximumHeight(200);
    vlayout->addWidget(gradelist);

    QLabel *removelabel = new QLabel("To remove/delete a grade,"
                                     "please select any grade above and click the delete button below.",
                                     viewgradepage);
    removelabel->setWordWrap(true);
    removelabel->setMaximumHeight(40);
    QPushButton *deletebtn = new QPushButton("Delete selected grade(s)", viewgradepage);
    auto backbtn = new QPushButton("back", viewgradepage);

    vlayout->addWidget(removelabel);
    auto hbox = new QHBoxLayout();
    hbox->addWidget(backbtn);
    hbox->addWidget(deletebtn);
    vlayout->addLayout(hbox);

    LoadGrades();
    gradelist->setModel(grademodel);
    gradelist->setSelectionMode(QAbstractItemView::MultiSelection);

    connect(deletebtn, &QPushButton::clicked, this, [this, gradelist]()
            {
                QModelIndexList selected = gradelist->selectionModel()->selectedIndexes();
                if (selected.isEmpty())
                {
                    QMessageBox::warning(this, "No selection", "Please select at least one grade to delete.");
                    return;
                }
                QString grdName;
                if (selected.size() == 1)
                {
                    grdName = selected.first().data(Qt::DisplayRole).toString();
                }
                QString text = (selected.size() > 1) ? "Are you sure you want to delete " + QString::number(selected.size()) + " grades?" : "Are you sure you want to delete " + grdName + "?";

                auto reply = QMessageBox::question(this, "Confirm deletion", text, QMessageBox::Yes | QMessageBox::No);
                if (reply == QMessageBox::No)
                {
                    return;
                }
                QSet<int> rows;
                for (const QModelIndex &idx : selected)
                    rows.insert(idx.row());

                QStringList gradeNames;
                for (int row : rows)
                    gradeNames << QString::fromStdString(grademodel->getGradeAt(row).name());

                int total = gradeNames.size();
                auto failed = std::make_shared<std::atomic<bool>>(false);
                auto count = std::make_shared<std::atomic<int>>(0);
                auto failedgrades = std::make_shared<QStringList>();

                for (const auto name : gradeNames)
                {
                    QFuture<void> future = QtConcurrent::run([this, name, failedgrades, failed, count, total]()
                                                             {
                                                                 try
                                                                 {
                                                                     std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
                                                                     std::string s_id = currentUser.school_id.toStdString();
                                                                     auto grade_name = name.toStdString();
                                                                     client.RemoveGrade(grade_name, s_id, user);
                                                                 }
                                                                 catch (const std::exception &e)
                                                                 {
                                                                     *failed = true;
                                                                     QMetaObject::invokeMethod(this, [this, e, name, failedgrades]()
                                                                                               {
                        failedgrades->append(name);
                        QMessageBox::critical(this,"Deletion error",QString::fromStdString(e.what()));
                        return; }, Qt::QueuedConnection);
                                                                 }
                                                                 catch (...)
                                                                 {
                                                                     *failed = true;

                                                                     QMetaObject::invokeMethod(this, [this, name, failedgrades]()
                                                                                               {
                        failedgrades->append(name);
                        QMessageBox::critical(this,"Deletion error","An unknown error occurred while deleting the grade.");
                        return; }, Qt::QueuedConnection);
                                                                 }
                                                                 if (++(*count) == total)
                                                                 {
                                                                     if (*failed)
                                                                     {
                                                                         QMetaObject::invokeMethod(this, [this, failedgrades]()
                                                                                                   {
                            QString failedList=failedgrades->join(", ");
                            QMessageBox::warning(this,"Partial deletion","Some grades could not be deleted: "+failedList);
                            LoadGrades(); }, Qt::QueuedConnection);
                                                                     }
                                                                     else
                                                                     {
                                                                         QMetaObject::invokeMethod(this, [this]()
                                                                                                   {
                            QMessageBox::information(this,"Deletion successful","Selected grade(s) deleted successfully.");
                            LoadGrades(); }, Qt::QueuedConnection);
                                                                     }
                                                                 }
                                                             });
                } });

    connect(backbtn, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(gradepage); });
}
void SchoolApp::buildupdategradepage()
{
    updategradepage = new QWidget();
    updategradepage->setStyleSheet(setpagestyle());

    auto *vlayout = new QVBoxLayout(updategradepage);
    auto *title = new QPlainTextEdit("Manage grades here:", updategradepage);
    title->setMaximumHeight(60);
    title->setReadOnly(true);
    QLabel *gradelabel = new QLabel("Select grade to update", updategradepage);
    gradecombo = new QComboBox();
    gradecombo->setMaximumWidth(100);
    auto hbox = new QHBoxLayout();
    hbox->addWidget(gradelabel);
    hbox->addWidget(gradecombo);
    hbox->addStretch();
    LoadGrades();
    gradecombo->setModel(grademodel);
    gradecombo->setCurrentIndex(-1);

    QLabel *c_namelabel = new QLabel("Edit grade name:", updategradepage);
    auto *nameinput = new QLineEdit(updategradepage);
    nameinput->setMaximumWidth(210);
    auto *c_teacher = new QLabel("Current grade supervisor:", updategradepage);
    auto *teacherinput = new QLineEdit(updategradepage);
    teacherinput->setReadOnly(true);
    teacherinput->setMaximumWidth(200);
    auto *new_teacher = new QLabel("Select to assign a new grade supervisor/Class teacher:", updategradepage);
    auto *teachercombo = new QComboBox(updategradepage);
    teachercombo->setMaximumWidth(180);
    if (teachermodel->rowCount() <= 0)
        LoadTeachers();
    teachercombo->setModel(teachermodel);
    teachercombo->setCurrentIndex(-1);

    auto addsubjlabel = new QLabel("To add learning areas to the grade, select the list below.", updategradepage);
    addsubjlabel->setWordWrap(true);
    addsubjlabel->setMaximumHeight(40);
    QListView *addsubjlist = new QListView(updategradepage);
    addsubjlist->setModel(subjectmodel);
    addsubjlist->setSelectionMode(QAbstractItemView::MultiSelection);
    addsubjlist->setMinimumHeight(70);

    QLabel *remvsubjlabel = new QLabel("Select a learning area and click delete to remove it from the grade.", updategradepage);
    QComboBox *remvsubjcombo = new QComboBox(updategradepage);
    remvsubjcombo->setMaximumWidth(200);
    remvsubjlabel->setWordWrap(true);
    remvsubjlabel->setMaximumHeight(40);

    remvsubjcombo->setCurrentIndex(0);
    auto rmvhbox = new QHBoxLayout();
    rmvhbox->addWidget(remvsubjlabel);
    rmvhbox->addWidget(remvsubjcombo);
    rmvhbox->addStretch();
    auto remvsubjbtn = new QPushButton("Delete selected subject", updategradepage);

    auto *hbox1 = new QHBoxLayout();
    hbox1->addWidget(c_namelabel);
    hbox1->addWidget(nameinput);
    hbox1->addStretch();
    auto *hbox2 = new QHBoxLayout();
    hbox2->addWidget(c_teacher);
    hbox2->addWidget(teacherinput);
    hbox2->addStretch();
    auto *hbox3 = new QHBoxLayout();
    hbox3->addWidget(new_teacher);
    hbox3->addWidget(teachercombo);
    hbox3->addStretch();
    vlayout->addWidget(title);
    vlayout->addLayout(hbox);
    vlayout->addLayout(hbox1);
    vlayout->addLayout(hbox2);
    vlayout->addLayout(hbox3);
    vlayout->addWidget(addsubjlabel);
    vlayout->addWidget(addsubjlist);
    vlayout->addLayout(rmvhbox);
    vlayout->addWidget(remvsubjbtn);

    QPushButton *savebtn = new QPushButton("Save changes", updategradepage);
    savebtn->setEnabled(false);
    QPushButton *backbtn = new QPushButton("back", updategradepage);
    auto hbox5 = new QHBoxLayout();
    hbox5->addWidget(savebtn);
    hbox5->addWidget(backbtn);
    vlayout->addLayout(hbox5);

    connect(gradecombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, remvsubjcombo, nameinput, teacherinput](int index)
            {
        if(index<0||index>=grademodel->rowCount())return;
    
        const Return_Grade& grade=grademodel->getGradeAt(index);
        QString gradeName=QString::fromStdString(grade.name());
        int code=grade.grade_teacher_code();
        remvsubjcombo->clear();
        remvsubjcombo->addItem("--select subject--");
        for(const auto& sub:grade.subjects()){
            remvsubjcombo->addItem(QString::fromStdString(sub.subject()));
        }

        nameinput->setText(gradeName);
        if(code<=0){
            teacherinput->setText("No teacher assigned!");
        }
        else{
        auto t_index=teachermodel->getTeacherByCode(code);
        if(t_index<0){teacherinput->setText("Teacher not found!");}
        else{
        const Teacher& tr=teachermodel->getTeacherAt(t_index);
        teacherinput->setText(QString::fromStdString(tr.name()));
        oldgradename=QString::fromStdString(grade.name());
        }} });
    connect(nameinput, &QLineEdit::textChanged, this, [this, savebtn](const QString &text)
            { savebtn->setEnabled(text.trimmed() != oldgradename); });

    connect(teachercombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, savebtn](int index)
            {
        if(index<0||index>=teachermodel->rowCount())return;
        const Teacher& teacher=teachermodel->getTeacherAt(index);
        teachercode=teacher.code();
        savebtn->setEnabled(true); });

    connect(backbtn, &QPushButton::clicked, this, [this, teacherinput, savebtn, nameinput]()
            {
        savebtn->setEnabled(false);
        if(nameinput)nameinput->clear();
        if(teacherinput)teacherinput->clear();
        gradecombo->setCurrentIndex(-1);
        stack->setCurrentWidget(gradepage); });

    connect(savebtn, &QPushButton::clicked, this, [this, nameinput, addsubjlist, savebtn, teachercombo]()
            {
                savebtn->setEnabled(false);
                gradecombo->setEnabled(false);
                teachercombo->setEnabled(false);
                nameinput->setEnabled(false);

                QModelIndexList selected = addsubjlist->selectionModel()->selectedIndexes();
                std::vector<std::pair<int, std::string>> selected_subjects;
                for (const QModelIndex &index : selected)
                {
                    int code = index.data(Qt::UserRole).toInt();
                    std::string name = subjectmodel->getAt(index.row()).trimmed().toStdString();
                    selected_subjects.emplace_back(code, name);
                }

                auto current_grade = gradecombo->currentText().toStdString();
                auto newgradename = nameinput->text().toStdString();

                if (current_grade.empty() || teachercode <= 0)
                {
                    QMessageBox::warning(this, "warning", "Please select a grade and assign a grade supervisor.");
                    savebtn->setEnabled(true);
                    nameinput->setEnabled(true);
                    gradecombo->setEnabled(true);
                    teachercombo->setEnabled(true);
                    return;
                }
                QFuture<void> future = QtConcurrent::run([this, newgradename, current_grade, selected_subjects]()
                                                         {
            try{
            std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string s_id=currentUser.school_id.toStdString();
                if(newgradename==current_grade&&selected_subjects.empty()){
                    std::string reply=client.UpdateGrade(teachercode,current_grade,s_id,user);
                    QMetaObject::invokeMethod(this,[this,reply](){
                        QMessageBox::information(this,"updated",QString::fromStdString(reply));
                    },Qt::QueuedConnection);
                }
                else{
                    std::string reply=client.UpdateGrade(teachercode,current_grade,s_id,user,newgradename,selected_subjects);
                    QMetaObject::invokeMethod(this,[this,reply](){
                        QMessageBox::information(this,"updated",QString::fromStdString(reply));
                    },Qt::QueuedConnection);
                }
            }
            catch(const std::runtime_error&e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    }
                    else {
                        QMessageBox::critical(this,"error",e);
                    }
                },Qt::QueuedConnection);
            }
            catch(const std::exception&e){
                auto msg=std::string(e.what());
                QMetaObject::invokeMethod(this,[this,msg](){
                    QMessageBox::critical(this,"error",QString::fromStdString(msg));
                });
            } });
                QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
                QPointer<QFutureWatcher<void>> safewatcher(watcher);
                connect(watcher, &QFutureWatcher<void>::finished, this, [this, safewatcher, teachercombo, savebtn, nameinput]()
                        {
            if(!safewatcher)return;
            
            if(nameinput)nameinput->clear();
            savebtn->setEnabled(true);
            nameinput->setEnabled(true);
            gradecombo->setEnabled(true); gradecombo->setCurrentIndex(-1);
            teachercombo->setEnabled(true); teachercombo->setCurrentIndex(-1);
            LoadGrades();
           
            safewatcher->deleteLater(); });
                watcher->setFuture(future); });
    connect(remvsubjbtn, &QPushButton::clicked, this, [this, remvsubjcombo, remvsubjbtn]()
            {
        remvsubjbtn->setEnabled(false);
        gradecombo->setEnabled(false);
        auto subject_name = remvsubjcombo->currentText().toStdString();
        auto grade_name = gradecombo->currentText().trimmed().toStdString();
        int grade_index = grademodel->getGradeByName(grade_name);
        const Return_Grade &grade = grademodel->getGradeAt(grade_index);

        if (subject_name == "--select subject--")
        {
            QMessageBox::warning(this, "field required", "Please select a subject to remove from the grade.");
            remvsubjbtn->setEnabled(true);
            gradecombo->setEnabled(true);
            return;
        }
        std::vector<std::pair<int, std::string>> subjects;
        for (const auto &sub : grade.subjects())
        {
            if (sub.subject() == subject_name)
            {
                subjects.emplace_back(sub.code(), sub.subject());
                break;
            }
        }
        QFuture<void> future = QtConcurrent::run([this, subjects, grade = grade.name(), remvsubjbtn, remvsubjcombo]()
                                                 {
            try{
            std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string s_id=currentUser.school_id.toStdString();
                std::string reply=client.Delete_GradeSubjects(grade,s_id,subjects,user);
                QMetaObject::invokeMethod(this,[this,reply,remvsubjbtn,remvsubjcombo](){
                    remvsubjbtn->setEnabled(true);
                     gradecombo->setEnabled(true);
                     remvsubjcombo->setCurrentIndex(0);
                     LoadGrades();
                    QMessageBox::information(this,"Deleted",QString::fromStdString(reply));
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what()),remvsubjbtn,remvsubjcombo](){
                    remvsubjbtn->setEnabled(true);
                     gradecombo->setEnabled(true);
                     remvsubjcombo->setCurrentIndex(0);
                     if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                     }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                     }
                     else {
                    QMessageBox::critical(this,"Deletion error",e);
                    }
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e,remvsubjbtn,remvsubjcombo](){
                    remvsubjbtn->setEnabled(true);
                    remvsubjcombo->setCurrentIndex(0);
                    QMessageBox::critical(this,"Deletion error",QString::fromStdString(e.what()));
                },Qt::QueuedConnection);
            }
        });
        QFutureWatcher<void>*watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });
}
void SchoolApp::LoadGrades()
{
    try
    {
        std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
        std::string s_id = currentUser.school_id.toStdString();
        GradeList list = client.FindGrades(s_id, user);
        std::vector<Return_Grade> gradesvec;
        for (const auto &grd : list.grades())
        {
            gradesvec.push_back(grd);
        }
        grademodel->clear();
        grademodel->setGrades(gradesvec);
    }
    catch (const std::runtime_error &e)
    {
        auto msg = QString::fromStdString(e.what());
        if (msg.contains("Connection timed out") || msg.contains("failed to connect"))
        {
            QMessageBox::critical(this, "Error", "Failed to connect. Please check your internet connection and try again.");
        }
        else if (msg.contains("No suitable servers found"))
        {
            QMessageBox::critical(this, "Server error", "Server is currently unavailable, please try again later");
        }
        else
        {
            QMessageBox::critical(this, "Critical", msg);
        }
    }
    catch (const std::exception &e)
    {
        auto msg = std::string(e.what());
        QMessageBox::critical(this, "Critical", QString::fromStdString(msg));
    }
}
void SchoolApp::LoadTeachers()
{
    try
    {
        std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
        std::string s_id = currentUser.school_id.toStdString();
        TeachersList list = client.GetTeachers(s_id, user);
        std::vector<Teacher> teachers;

        for (const auto &trs : list.teachers())
        {
            teachers.push_back(trs);
        }
        teachermodel->clear();
        teachermodel->setTeachers(teachers);
    }
    catch (const std::runtime_error &e)
    {
        auto msg = QString::fromStdString(e.what());
        if (msg.contains("Connection timed out") || msg.contains("failed to connect"))
        {
            QMessageBox::critical(this, "Error", "Failed to connect. Please check your internet connection and try again.");
        }
        else if (msg.contains("No suitable servers found"))
        {
            QMessageBox::critical(this, "Server error", "Server is currently unavailable, please try again later");
        }
        else
        {
            QMessageBox::critical(this, "Critical", QString::fromStdString(e.what()));
        }
    }
    catch (const std::exception &e)
    {
        auto msg = std::string(e.what());
        QMessageBox::critical(this, "Critical", QString::fromStdString(msg));
    }
}
void SchoolApp::LoadStudents()
{
    try
    {
        std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
        std::string s_id = currentUser.school_id.toStdString();
        auto list = client.GetStudents(s_id, user);

        std::map<std::string, School::Student> studevec;
        for (const auto &st : list.students())
        {
            studevec.emplace(st.upi_no(), st);
        }
        studentlist->setStudents(studevec);
    }
    catch (const std::runtime_error &e)
    {
        auto msg = QString::fromStdString(e.what());
        if (msg.contains("Connection timed out") || msg.contains("failed to connect"))
        {
            QMessageBox::critical(this, "Connection error", "Check your internet connection!");
        }
        else if (msg.contains("No suitable servers found"))
        {
            QMessageBox::critical(this, "Server error", "Server is currently unavailable, try again later");
        }
        else
        {
            QMessageBox::critical(this, "Critical", msg);
        }
    }
    catch (const std::exception &e)
    {
        auto msg = QString::fromStdString(e.what());
        QMessageBox::critical(this, "Critical", msg);
    }
}
void SchoolApp::onGradeClicked()
{
    stack->setCurrentWidget(gradepage);
}
void SchoolApp::onCreateGradeClicked()
{
    stack->setCurrentWidget(addgradepage);
}
void SchoolApp::onViewGradesClicked()
{
    stack->setCurrentWidget(viewgradepage);
}
void SchoolApp::onUpdateGradeClicked()
{
    stack->setCurrentWidget(updategradepage);
}
void SchoolApp::SetupTeacherPage()
{
    teacherpage = new QWidget(this);
    viewteacherpage = new QWidget();

    buildaddteacherpage();
    initTeacherRolePage();
    // buildremoveteacherpage();

    // viewteacherpage setup
    teacherTable = new QTableView(viewteacherpage);

    teacherTable = new QTableView(viewteacherpage);
    teacherdisplay = new QStandardItemModel(teacherTable);
    teacherTable->setModel(teacherdisplay);
    buildviewteacherpage();

    stack->addWidget(addteacherpage);
    stack->addWidget(viewteacherpage);
    // stack->addWidget(removeteacherpage);
    stack->addWidget(teacherrolepage);
}
void SchoolApp::buildaddteacherpage()
{
    addteacherpage = new QWidget();
    addteacherpage->setStyleSheet(setpagestyle());

    QPlainTextEdit *title = new QPlainTextEdit("Fill in the details below to add a teacher", addteacherpage);
    title->setFont(QFont("Times", 15));
    title->setReadOnly(true);
    title->setMaximumHeight(60);
    vteacherlayout = new QVBoxLayout(addteacherpage);
    vteacherlayout->setSpacing(15);
    // input details
    auto *namelabel1 = new QLabel("First name:", addteacherpage);
    t_nameinput1 = new QLineEdit();
    t_nameinput1->setFocus();
    t_nameinput1->setMaximumWidth(200);
    auto *namelabel2 = new QLabel("Second name:", addteacherpage);
    t_nameinput2 = new QLineEdit(addteacherpage);
    t_nameinput2->setPlaceholderText("optional");
    t_nameinput2->setMaximumWidth(200);
    auto *namelabel3 = new QLabel("Last name:", addteacherpage);
    t_nameinput3 = new QLineEdit(addteacherpage);
    t_nameinput3->setMaximumWidth(200);

    auto *codelabel = new QLabel("Teacher's code:", addteacherpage);
    t_codeinput = new QLineEdit();
    t_codeinput->setValidator(new QIntValidator(1, 1000, t_codeinput));
    t_codeinput->setPlaceholderText("e.g 101");
    t_codeinput->setMaximumWidth(100);

    auto *usernamelabel = new QLabel("set username", addteacherpage);
    auto *usernameinput = new QLineEdit(addteacherpage);
    usernameinput->setMaximumWidth(230);
    auto *huserbox = new QHBoxLayout();
    huserbox->addWidget(usernamelabel);
    huserbox->addWidget(usernameinput);
    huserbox->addStretch();

    auto *hbox2 = new QHBoxLayout();
    auto *hboxlastname = new QHBoxLayout();
    hboxlastname->addWidget(namelabel3);
    hboxlastname->addWidget(t_nameinput3);
    hboxlastname->addStretch();
    auto *teachlabel = new QLabel("Select teaching grade(s) and learning area(s):", addteacherpage);
    auto *addsubbtn = new QPushButton("+add", addteacherpage);
    hbox2->addWidget(teachlabel);
    hbox2->addWidget(addsubbtn);
    auto *savebtn = new QPushButton("save", addteacherpage);
    auto *backbtn = new QPushButton("back", addteacherpage);
    auto *hbox1 = new QHBoxLayout();
    auto *hbox = new QHBoxLayout();
    hbox->addWidget(namelabel1);
    hbox->addWidget(t_nameinput1);
    hbox->addWidget(namelabel2);
    hbox->addWidget(t_nameinput2);
    hbox->addStretch();

    hbox1->addWidget(codelabel);
    hbox1->addWidget(t_codeinput);
    hbox1->addStretch();
    auto *hbox3 = new QHBoxLayout();
    hbox3->addWidget(savebtn);
    hbox3->addWidget(backbtn);

    vteacherlayout->addWidget(title, 2);
    vteacherlayout->addLayout(hbox, 2);
    vteacherlayout->addLayout(hboxlastname, 2);
    vteacherlayout->addLayout(hbox1, 2);
    vteacherlayout->addLayout(huserbox, 2);
    vteacherlayout->addLayout(hbox2, 2);
    vteacherlayout->addLayout(hbox3, 2);

    connect(t_nameinput1, &QLineEdit::textChanged, this, [this, usernameinput]()
            { updateusername(usernameinput); });
    connect(t_nameinput3, &QLineEdit::textChanged, this, [this, usernameinput]()
            { updateusername(usernameinput); });
    connect(t_codeinput, &QLineEdit::textChanged, this, [this, usernameinput]()
            { updateusername(usernameinput); });

    usernameinput->setReadOnly(false);
    // user can edit username if they want

    connect(addsubbtn, &QPushButton::clicked, this, [this]()
            { addgrades_subjects(vteacherlayout); });
    connect(backbtn, &QPushButton::clicked, this, [this, usernameinput]()
            {
        if(t_codeinput)t_codeinput->clear();
        if(t_nameinput1)t_nameinput1->clear();
        if(t_nameinput2)t_nameinput2->clear();
        if(t_nameinput3)t_nameinput3->clear();
        if(usernameinput)usernameinput->clear();
        for(auto hlayout:templayouts){
            vteacherlayout->removeItem(hlayout);
            while(QLayoutItem* item=hlayout->takeAt(0)){
                if(auto w=item->widget())delete w;
                delete item;
            }
            delete hlayout;
        }
        templayouts.clear();
        grds_subjects.clear();
        stack->setCurrentWidget(viewteacherpage); });
    connect(savebtn, &QPushButton::clicked, this, [this, usernameinput]()
            {
        auto name1=t_nameinput1->text().trimmed().toStdString();
        auto name2=t_nameinput2->text().trimmed().toStdString();
        auto name3=t_nameinput3->text().trimmed().toStdString();
        std::string name;
        if(name1.empty()||name3.empty()){
            QMessageBox::warning(this,"Invalid!","Please put a valid first and last name.");
            return;
        }
        if(name2.empty()){
            name=name1+" "+name3;
        }else{
            name=name1+" "+name2+" "+name3;
        }
        
        int t_code=t_codeinput->text().trimmed().toInt();
        if(t_code<=0||name.empty()){
            QMessageBox::warning(this,"Invalid!","Please put a valid name and code.");
            return;
        }
        std::string usern=usernameinput->text().trimmed().toStdString();
        QFuture<void>future=QtConcurrent::run([this,name,usernameinput,t_code,usern](){
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                Teacher teacher;
                teacher.set_name(name);
                teacher.set_code(t_code);
                teacher.set_role(Role::TEACHER);
                School::loginDetails details;
                details.set_username(usern);
                details.set_password("123456");
                for(const auto& [grd,sub]:grds_subjects){
                    std::string grade=grd->currentText().trimmed().toStdString();
                    std::string l_area=sub->currentText().trimmed().toStdString();
                    auto subs=teacher.add_grade_subs();
                    subs->set_grade(grade);
                    subs->set_subject(l_area);
                }
                std::string s_id=currentUser.school_id.toStdString();
                //check if username contain scholl_id if not add it
                QString UserName=usernameinput->text().trimmed();
                if(!UserName.endsWith("@"+currentUser.school_id)){
                    UserName=UserName+"@"+currentUser.school_id;
                    details.set_username(UserName.toStdString());
                }
                auto response=client.AddTeacher(teacher,details,s_id,user);
                QMetaObject::invokeMethod(this,[this,usernameinput,response=QString::fromStdString(response)](){
                    QString us_name=usernameinput->text().trimmed();
                    QString reply=response+"\n username is: "+us_name+". You can use 123456 as password to login or reset your password.";
                QMessageBox::information(this,"Information",reply);
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    }
                    else {
                        QMessageBox::critical(this,"Error",e);
                    }
                },Qt::QueuedConnection);
                
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e](){
                    std::string msg=std::string(e.what());
                    QMessageBox::critical(this,"Error",QString::fromStdString(msg));
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this]{
                    QMessageBox::critical(this,"Error","Unexpected occured!");
                },Qt::QueuedConnection);
            }
        });
        QFutureWatcher<void>*watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return;
                LoadTeachers();
                
                if(t_codeinput)t_codeinput->clear();
                if(t_nameinput1)t_nameinput1->clear();
                if(t_nameinput2)t_nameinput2->clear();
                if(t_nameinput3)t_nameinput3->clear();

                for(const auto& layout:templayouts){
                        vteacherlayout->removeItem(layout);
                        while(QLayoutItem* item=layout->takeAt(0)){
                            if(QWidget *w=item->widget()){
                                delete w;
                            }
                            delete item;
                        }
                    }
                    templayouts.clear();
                 grds_subjects.clear();
           
            safewatcher->deleteLater();

        });
        watcher->setFuture(future); });
}
void SchoolApp::updateusername(QLineEdit *usernameinput)
{
    QString first = t_nameinput1->text().trimmed().toLower();
    QString last = t_nameinput3->text().trimmed().toLower();
    QString code = t_codeinput->text().trimmed();

    if (first.isEmpty() || last.isEmpty() || code.isEmpty())
    {
        usernameinput->clear();
        return;
    }
    QString s_id = currentUser.school_id;
    QString username = first + last + code + "@" + s_id;
    usernameinput->setText(username);
}
void SchoolApp::addgrades_subjects(QVBoxLayout *vteacherlayout)
{
    if (grademodel->rowCount() == 0)
        LoadGrades();

    auto *gradelabel = new QLabel("Grade:");
    auto *subjlabel = new QLabel("Learning area:");
    QComboBox *gradeinput = new QComboBox();
    QComboBox *subjectinput = new QComboBox();

    for (int i = 0; i < grademodel->rowCount(); ++i)
    {
        gradeinput->addItem(QString::fromStdString(grademodel->getGradeAt(i).name()));
    }
    connect(gradeinput, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, subjectinput](int index)
            {
        
        subjectinput->clear();
        if(index<0)return;
        const Return_Grade& grd=grademodel->getGradeAt(index);
        for(const auto& sub:grd.subjects()){
            subjectinput->addItem(QString::fromStdString(sub.subject()));
        } });

    auto *thbox = new QHBoxLayout();
    thbox->addWidget(gradelabel);
    thbox->addWidget(gradeinput);
    thbox->addWidget(subjlabel);
    thbox->addWidget(subjectinput);
    grds_subjects.emplace_back(gradeinput, subjectinput);
    templayouts.push_back(thbox);

    int pos = std::max(vteacherlayout->count() - 1, 0);
    vteacherlayout->insertLayout(pos, thbox, 1);
}

void SchoolApp::DeleteTeacher(int code)
{
    QFuture<void> future = QtConcurrent::run([this, code]()
                                             {
                                                 try
                                                 {
                                                     std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
                                                     std::string s_id = currentUser.school_id.toStdString();
                                                     client.RemoveTeacher(code, s_id, user);
                                                     QMetaObject::invokeMethod(this, [this]()
                                                                               {
                LoadTeachers();
                QMessageBox::information(this,"deleted","Deleted Successfully!"); });
                                                 }
                                                 catch (const std::runtime_error &e)
                                                 {
                                                     QMetaObject::invokeMethod(this, [this, e=QString::fromStdString(e.what())]()
                                                        { if(e.contains("Connection timed out")||e.contains("failed to connect")){
                                                            QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                                                        }else if(e.contains("No suitable servers found")){
                                                            QMessageBox::critical(this,"Server error","Server is currently unavailable, please try again later!");
                                                        }
                                                        else {
                                                            QMessageBox::critical(this, "Error", e); 
                                                        }
                                                        
                                                        });
                                                 }
                                                 catch (const std::exception &e)
                                                 {
                                                     QMetaObject::invokeMethod(this, [this, e]()
                                                                               {
                std::string msg=std::string(e.what());
                QMessageBox::critical(this,"Error",QString::fromStdString(msg)); });
                                                 }
                                                 catch (...)
                                                 {
                                                     QMetaObject::invokeMethod(this, [this]()
                                                                               { QMessageBox::critical(this, "Error", "Unexpected occured!"); });
                                                 } });
    QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
    QPointer<QFutureWatcher<void>> safewatcher(watcher);
    connect(watcher, &QFutureWatcher<void>::finished, this, [this, safewatcher]()
            {
        if(!safewatcher)return;
        safewatcher->deleteLater(); });
    watcher->setFuture(future);
}

void SchoolApp::buildviewteacherpage()
{
    viewteacherpage->setStyleSheet(setpagestyle());
    if (viewteacherpage->layout())
    {
        QLayout *oldLayout = viewteacherpage->layout();
        QLayoutItem *item;

        while ((item = oldLayout->takeAt(0)))
        {
            if (QWidget *w = item->widget())
            {
                w->deleteLater();
            }
            delete item;
        }
        delete oldLayout;
    }
    QPushButton *addteacherbtn = new QPushButton("Add Teacher", viewteacherpage);

    if (teachermodel->rowCount() <= 0)
    {
        QMessageBox::information(this, "Empty", "Teacherslist is empty");
    }
    teacherdisplay->clear();

    teacherdisplay->setColumnCount(isAdmin() ? 5 : 3);
    teacherdisplay->setHorizontalHeaderLabels(
        isAdmin()
            ? QStringList{"Code", "Name", "Role", "Action", "Delete"}
            : QStringList{"Code", "Name", "Role"});
    teacherTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    teacherTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    teacherTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    teacherTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    teacherTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    teacherTable->horizontalHeader()->setStretchLastSection(false);

    for (int i = 0; i < teachermodel->rowCount(); i++)
    {
        const School::Teacher &teacher = teachermodel->getTeacherAt(i);
        QList<QStandardItem *> row;
        row << new QStandardItem(QString::number(teacher.code()))
            << new QStandardItem(QString::fromStdString(teacher.name()))
            << new QStandardItem(QString::fromStdString(School::Role_Name(teacher.role())));
        if (isAdmin())
        {
            row << new QStandardItem("update")
                << new QStandardItem("del");
        }
        teacherdisplay->appendRow(row);
    }

    auto *title = new QPlainTextEdit("List of teaching staff:", viewteacherpage);
    title->setFont(QFont("Times", 14));
    title->setMaximumHeight(55);
    title->setReadOnly(true);
    QVBoxLayout *vlayout = new QVBoxLayout(viewteacherpage);
    vlayout->addWidget(addteacherbtn);
    vlayout->addWidget(title);
    vlayout->addWidget(teacherTable);
    QPushButton *backbtn = new QPushButton("back", viewteacherpage);

    connect(addteacherbtn, &QPushButton::clicked, this, &SchoolApp::onAddTeacherClicked);

    connect(teacherTable, &QTableView::clicked, this, [this](const QModelIndex &index)
            {
        if(isAdmin()&&index.column()==3){
            auto* item=teacherdisplay->item(index.row(),0);
            if(!item)return;
            int code=item->text().toInt();
            buildteacherrolepage(code);
            stack->setCurrentWidget(teacherrolepage);
        }
        else if(isAdmin()&&index.column()==4){
            auto* item=teacherdisplay->item(index.row(),0);
            if(!item)return;
            int code=item->text().toInt();
            QString name=teacherdisplay->item(index.row(),1)->text();
            auto reply=QMessageBox::question(this,"delete","Do you want to delete "+name,
                QMessageBox::No|QMessageBox::Yes);
            if(reply==QMessageBox::No){
                return;
            }
            DeleteTeacher(code);
        } 
        else if(isAdmin()&&index.column()==2){
            auto* item=teacherdisplay->item(index.row(),0);
            if(!item)return;
            int code=item->text().toInt();
             auto t_index= teachermodel->getTeacherByCode(code);
            const School::Teacher &teacher = teachermodel->getTeacherAt(t_index);
            if(teacher.role()==Role::DEVELOPER){
                QMessageBox::information(this,"Role change not allowed","You cannot change the role of a developer!");
                return;
            }
            else if(teacher.role()==Role::HOI||teacher.role()==Role::PRINCIPAL){
                QMessageBox::information(this,"Role change not allowed","You cannot change the role of a head of institution or principal!");
                return;
            }
            else if(teacher.role()==Role::TEACHER){
                auto reply=QMessageBox::question(this,"Promote","Do you want to make "+QString::fromStdString(teacher.name())+" an admin?",
                    QMessageBox::No|QMessageBox::Yes);
                    if(reply==QMessageBox::Yes){
                        UpdateAdminStatus(code,true);
                    }
            }else{
                auto reply=QMessageBox::question(this,"Remove Admin","Do you want to remove admin privileges from "+QString::fromStdString(teacher.name())+"?",
                    QMessageBox::No|QMessageBox::Yes);
                    if(reply==QMessageBox::Yes){
                        UpdateAdminStatus(code,false);
                    }
            }
            
        } });

    vlayout->addWidget(backbtn);
    vlayout->addStretch();
    connect(backbtn, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(homepage); });
}
void SchoolApp::DeleteLayouts(QLayout *layout)
{
    if (!layout)
        return;
    while (layout->count() > 2)
    {
        QLayoutItem *item = layout->takeAt(1);
        if (QWidget *w = item->widget())
        {
            delete w;
        }
        if (QLayout *childlayout = item->layout())
        {
            DeleteLayouts(childlayout);
        }
        delete item;
    }
}
void SchoolApp::initTeacherRolePage()
{
    teacherrolepage = new QWidget();
    teacherrolepage->setStyleSheet(setpagestyle());
    vrolelayout = new QVBoxLayout(teacherrolepage);

    namelabel = new QLabel("Name:");
    nameinput = new QLineEdit();
    nameinput->setReadOnly(true);

    auto *namehbox = new QHBoxLayout();
    namehbox->addWidget(namelabel);
    namehbox->addWidget(nameinput);
    namehbox->addStretch();

    vrolelayout->addLayout(namehbox);

    subjectText = new QPlainTextEdit("Current allocated classes");
    subjectText->setReadOnly(true);
    subjectText->setMaximumHeight(52);
    vrolelayout->addWidget(subjectText);

    checkboxLayout = new QVBoxLayout();
    vrolelayout->addLayout(checkboxLayout);

    deletlabel = new QLabel("Select classes above and click delete button");
    delbtn = new QPushButton("delete");

    auto *delhbox = new QHBoxLayout();
    delhbox->addWidget(deletlabel);
    delhbox->addWidget(delbtn);
    delhbox->addStretch();

    vrolelayout->addLayout(delhbox);

    // bottom UI
    title = new QPlainTextEdit("Assign lesson(s)/classes to a teacher");
    title->setReadOnly(true);
    title->setMaximumHeight(54);

    addsubbtn = new QPushButton("add");
    savebtn = new QPushButton("save changes");
    backbtn = new QPushButton("back");

    vrolelayout->addWidget(title);
    vrolelayout->addWidget(addsubbtn);
    vrolelayout->addWidget(savebtn);
    vrolelayout->addWidget(backbtn);
}
void SchoolApp::buildteacherrolepage(int code)
{
    if (!isAdmin())
        return;
    currentTeacherCode = code;

    int index = teachermodel->getTeacherByCode(code);
    if (index < 0)
    {
        QMessageBox::warning(this, "Error", "Teacher not found");
        return;
    }
    const School::Teacher &mwale = teachermodel->getTeacherAt(index);
    nameinput->setText(QString::fromStdString(mwale.name()));

    QLayoutItem *item;
    while ((item = checkboxLayout->takeAt(0)))
    {
        if (QWidget *w = item->widget())
        {
            w->deleteLater();
        }
        delete item;
    }
    gradeCheckContainer.clear();
    for (const auto &gs : mwale.grade_subs())
    {
        QString text = QString::fromStdString(gs.grade() + ": " + gs.subject());
        QCheckBox *cb = new QCheckBox(text);
        checkboxLayout->addWidget(cb);
        gradeCheckContainer.emplace_back(cb, gs);
    }
    disconnect(delbtn, nullptr, this, nullptr);
    connect(delbtn, &QPushButton::clicked, this, [this]()
            {
        std::vector<School::GradeSub> subToDelete;
        std::vector<QCheckBox*> toRemove;
        for(const auto& item : gradeCheckContainer){
            if(item.first->isChecked()){
                subToDelete.push_back(item.second);
                toRemove.push_back(item.first);
            }
        }
        if(subToDelete.empty()){
            QMessageBox::information(this,"Selection","No subject selected");
            return;
        }

        [[maybe_unused]] QFuture<void>future=QtConcurrent::run([this,subs = std::move(subToDelete),toRemove = std::move(toRemove)]()mutable{
            try{
                std::string user = "Name: " + currentUser.teachername.toStdString() +
                                   " code:" + std::to_string(currentUser.teachercode);
                std::string s_id = currentUser.school_id.toStdString();

                auto reply = client.DeleteTeacherSubject(user, currentTeacherCode, s_id, subs);

                QMetaObject::invokeMethod(this, [this,reply,toRemove = std::move(toRemove)]() mutable {
                    QMessageBox::information(this,"deleted",QString::fromStdString(reply));
                    LoadTeachers();
                    for(auto* cb : toRemove){
                        checkboxLayout->removeWidget(cb);
                        cb->deleteLater();
                    }
                },Qt::QueuedConnection);

            } catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    }
                    else{
                        QMessageBox::critical(this,"Error",e);
                    }
                },Qt::QueuedConnection);
            }
        }); });

    disconnect(savebtn, nullptr, this, nullptr);
    connect(savebtn, &QPushButton::clicked, this, [this]()
            {

        if(currentTeacherCode <= 0){
            QMessageBox::warning(this,"Warning","Please select a teacher.");
            return;
        }
        std::vector<GradeSub> subs;

        for(const auto& [grd,sub]:grds_subjects){
            GradeSub s;
            s.set_grade(grd->currentText().trimmed().toStdString());
            s.set_subject(sub->currentText().trimmed().toStdString());
            subs.push_back(s);
        }
        [[maybe_unused]] QFuture<void> future=QtConcurrent::run([this, subs]() {
            try{
                std::string user = "Name: " + currentUser.teachername.toStdString() +
                                   " code:" + std::to_string(currentUser.teachercode);
                std::string s_id = currentUser.school_id.toStdString();

                std::string reply = client.UpdateSubjects(s_id,subs,currentTeacherCode,user);

                QMetaObject::invokeMethod(this,[this, reply](){
                    LoadTeachers();
                    QMessageBox::information(this,"Information",
                        QString::fromStdString(reply));
                }, Qt::QueuedConnection);

            } catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    }
                    else{
                        QMessageBox::critical(this,"Error",e);
                    }
                }, Qt::QueuedConnection);
            }
        }); });
    disconnect(addsubbtn, nullptr, this, nullptr);

    connect(addsubbtn, &QPushButton::clicked, this, [this]()
            { addgrades_subjects(vrolelayout); });
    disconnect(backbtn, nullptr, this, nullptr);

    connect(backbtn, &QPushButton::clicked, this, [this]()
            {

        for(auto& layout : templayouts){
            vrolelayout->removeItem(layout);

            while(QLayoutItem* item = layout->takeAt(0)){
                if(QWidget* w = item->widget()) w->deleteLater();
                delete item;
            }
        }

        templayouts.clear();
        grds_subjects.clear();

        stack->setCurrentWidget(viewteacherpage); });
}
void SchoolApp::UpdateAdminStatus(int code, bool makeAdmin)
{
    if (!isAdmin())
        return;

    [[maybe_unused]] QFuture<void> future = QtConcurrent::run([=, this]()
                                                              {
        try{
            std::string user = "Name: " + currentUser.teachername.toStdString() +
                               " code:" + std::to_string(currentUser.teachercode);
            std::string s_id = currentUser.school_id.toStdString();

            School::Role status=School::TEACHER;
            if(makeAdmin)status=School::ADMIN;
            if(code==1){
                if(school_details.category=="SECONDARY"){
                    status=School::PRINCIPAL;
                }else{
                    status=School::HOI;
                }
            }
            auto up_code=code;
            School::UpdateAdminRoleRequest request;
            request.set_code(up_code);
            request.set_schoolid(s_id);
            request.set_new_role(status);
            auto reply=client.UpdateAdminRole(request,user);

            QMetaObject::invokeMethod(this,[this,reply=QString::fromStdString(reply)](){
                LoadTeachers();
                QMessageBox::information(this,"Information",reply);
            },Qt::QueuedConnection);
        }
        catch(const std::runtime_error& e){
            QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                if(e.contains("Connection timed out")||e.contains("failed to connect")){
                    QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                }else if(e.contains("No suitable servers found")){
                    QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                }
                else{
                    QMessageBox::critical(this,"Error",e);
                }
            },Qt::QueuedConnection);
        }
        catch(...){
            QMetaObject::invokeMethod(this,[this](){
                QMessageBox::critical(this,"Error","Unexpected error occured!");
            },Qt::QueuedConnection);
        } });
}

void SchoolApp::onTeacherClicked()
{
    // stack->setCurrentWidget(teacherpage);
    stack->setCurrentWidget(viewteacherpage);
}
void SchoolApp::onViewTeachersClicked()
{
    stack->setCurrentWidget(viewteacherpage);
}
void SchoolApp::onAddTeacherClicked()
{
    stack->setCurrentWidget(addteacherpage);
}
void SchoolApp::onTeacherRoleClicked()
{
    stack->setCurrentWidget(teacherrolepage);
}
void SchoolApp::onRemoveTeacherClicked()
{
    // stack->setCurrentWidget(removeteacherpage);
}
void SchoolApp::SetupExamPage()
{
    exampage = new QWidget();
    exampage->setStyleSheet(setpagestyle());

    auto *title = new QPlainTextEdit("Manage Assessments here");
    title->setMaximumHeight(60);
    title->setReadOnly(true);
    QVBoxLayout *vlayout = new QVBoxLayout(exampage);
    vlayout->setSpacing(10);
    auto *createbtn = new QPushButton("Create Exam");
    QPushButton *mygrdsbtn = new QPushButton("My teaching grades");
    QPushButton *managebtn = new QPushButton("Manage Existing Exams");
    QPushButton *downloadbtn = new QPushButton("downloads");

    QGridLayout *examgrid = new QGridLayout();
    examgrid->addWidget(createbtn, 0, 0);
    examgrid->addWidget(managebtn, 0, 1);
    examgrid->addWidget(mygrdsbtn, 1, 0);
    examgrid->addWidget(downloadbtn, 1, 1);

    QPushButton *backbtn = new QPushButton("back");
    vlayout->addWidget(title);
    vlayout->addLayout(examgrid);
    vlayout->addWidget(backbtn);

    buildcreateexampage();
    buildmygradespage();
    buildmanageexampage();
    builddownloadpage();

    stack->addWidget(createexampage);
    stack->addWidget(mygradepage);
    stack->addWidget(manageexampage);
    stack->addWidget(examdownloadpage);

    if (!isAdmin())
    {
        managebtn->setVisible(false);
        createbtn->setVisible(false);
    }

    connect(backbtn, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(homepage); });
    connect(downloadbtn, &QPushButton::clicked, this, [this]()
            { stack->setCurrentWidget(examdownloadpage); });
    connect(createbtn, &QPushButton::clicked, this, &SchoolApp::onCreateExamClicked);
    connect(mygrdsbtn, &QPushButton::clicked, this, &SchoolApp::onMyGradesClicked);
    connect(managebtn, &QPushButton::clicked, this, &SchoolApp::onManageExamClicked);
}
void SchoolApp::buildcreateexampage()
{
    createexampage = new QWidget();
    createexampage->setStyleSheet(setpagestyle());

    QVBoxLayout *vlayout = new QVBoxLayout(createexampage);
    vlayout->setSpacing(10);
    auto *typelabel = new QLabel("Select the type of Assessment:");
    QCheckBox *normalexam = new QCheckBox("Normal");
    QCheckBox *combinedexam = new QCheckBox("Combined");
    auto *typegroup = new QButtonGroup(this);
    typegroup->addButton(normalexam);
    typegroup->addButton(combinedexam);
    typegroup->setExclusive(true);

    auto *examtype_rowbox = new QHBoxLayout();
    examtype_rowbox->addWidget(typelabel);
    examtype_rowbox->addWidget(normalexam);
    examtype_rowbox->addWidget(combinedexam);
    examtype_rowbox->addStretch();
    vlayout->addLayout(examtype_rowbox);

    connect(combinedexam, &QCheckBox::toggled, this, [=, this](bool checked)
            {
        if(checked){
            CreateCombinedExam(vlayout);
        } });

    connect(normalexam, &QCheckBox::toggled, this, [=, this](bool checked)
            {

        while(vlayout->count()>1){
            QLayoutItem* item=vlayout->takeAt(1);
            if(QWidget* widget=item->widget()){
                widget->deleteLater();
            }else if(QLayout* childlayout=item->layout()){
                while(QLayoutItem* childitem=childlayout->takeAt(0)){
                    if(QWidget* childwidget=childitem->widget()){
                        childwidget->deleteLater();
                    }
                    delete childitem;
                }
            }
            delete item;
        }

        QLabel *namelabel = new QLabel("Assessment name:");
        examnameinput = new QLineEdit();
        examnameinput->setFocus();
        examnameinput->setMaximumWidth(250);
        QHBoxLayout *hbox = new QHBoxLayout();
        hbox->addWidget(namelabel);
        hbox->addWidget(examnameinput);
        hbox->addStretch();
        vlayout->addLayout(hbox);

        if(!checked)return;

        QHBoxLayout *hbox2 = new QHBoxLayout();
        hbox2->addWidget(new QLabel("Select term:"));
        termcombo = new QComboBox();
        hbox2->addWidget(termcombo);
        hbox2->addStretch();
        termcombo->addItems({"--select term--", "1", "2", "3"});
        auto *examgradlabel = new QPlainTextEdit("Select grades sitting for the Assessment:");
        examgradlabel->setMaximumHeight(50);
        examgradlabel->setReadOnly(true);

        auto *savebtn = new QPushButton("create");
        QPushButton *backbtn = new QPushButton("back");

        vlayout->addLayout(hbox2);
        vlayout->addWidget(examgradlabel);

        for (int i = 0; i < grademodel->rowCount(); ++i)
        {
            const Return_Grade &grde = grademodel->getGradeAt(i);
            QString name = QString::fromStdString(grde.name());
            auto *exambox = new QHBoxLayout();
            auto *grdlabel = new QCheckBox(name);

            QLabel *typelabel = new QLabel("select type:");
            auto *typecombo = new QComboBox();
            if (grde.level() == School::PRIMARY)
            {
                typecombo->addItems({"--select type--", "Single Paper"});
            }
            else
            {
                typecombo->addItems({"--select type--", "Single Paper", "Full Paper"});
            }

            typecombo->setCurrentIndex(0);
            typecombo->setEnabled(false);
            connect(grdlabel, &QCheckBox::toggled, typecombo, &QComboBox::setEnabled);

            exambox->addWidget(grdlabel);
            exambox->addWidget(typelabel);
            exambox->addWidget(typecombo);
            grade_rows.emplace_back(grdlabel, typecombo);
            vlayout->addLayout(exambox);
        }

        auto *hbox1 = new QHBoxLayout();
        hbox1->addWidget(savebtn);
        hbox1->addWidget(backbtn);
        vlayout->addLayout(hbox1); //});

    vlayout->addStretch();

    connect(backbtn, &QPushButton::clicked, this, [this]()
            {
        if(examnameinput)examnameinput->clear();
        termcombo->setCurrentIndex(0);
        stack->setCurrentWidget(exampage); });
    connect(savebtn, &QPushButton::clicked, this, [this]()
            {
        QString name=examnameinput->text().trimmed();
        QString year=QDate::currentDate().toString("yyyy");
        int ass_year=year.toInt();
        auto term=termcombo->currentText().trimmed();

        std::vector<std::pair<std::string,bool>>selected_grades;
        if(!grade_rows.empty()){
            for(const auto& row:grade_rows){
                if(row.first->isChecked()){
                    QString grade=row.first->text();
                    bool full=false;
                    if(row.second->currentText().trimmed()=="--select type--"){
                        auto msg="Exam type was not selected for "+grade;
                        QMessageBox::warning(this,"Selection",msg);
                        continue;
                    }
                    if(row.second->currentText().trimmed()=="Full Paper")full=true;
                    selected_grades.emplace_back(grade.toStdString(),full);
                }
            }
        }
       
        if(term=="--select term--"){
            QMessageBox::warning(createexampage,"warning","You've not selected the term!");
            return;
        }
        if(selected_grades.empty()){
            QMessageBox::warning(this,"No grade Selected","Please select at least one grade");
            return;
        }
        if(name.isEmpty()){
            QMessageBox::warning(createexampage,"warning","Assessment name is required.");
            return;
        }
        std::string ex_name=(name+" ("+term+", "+year+")").toStdString();
        int exam_term=term.toInt();

        QFuture<void>future=QtConcurrent::run([this,ex_name,exam_term,ass_year,selected_grades](){
            std::string s_id=currentUser.school_id.toStdString();
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                bool success=client.AddExam(ex_name,exam_term,ass_year,selected_grades,s_id,user);

                 QMetaObject::invokeMethod(this,[this,success](){
                    if(success){
                        for(const auto& cle:grade_rows){
                            cle.first->setChecked(false);
                            cle.second->setCurrentIndex(0);
                        }
                    
                        QMessageBox::information(this,"Assessment Creation","Assessment created successsfully.");
                        if(examnameinput)examnameinput->clear();
                        if(termcombo)termcombo->setCurrentIndex(0);

                        LoadGrades();
                        LoadExams();
                        LoadTeachers();
                        PopulateMyGradesPage();
                    }else{
                        QMessageBox::warning(this,"Assessment Creation","Failed to create assessment.");
                    }
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error&e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    } 
                    else {
                    QMessageBox::critical(this,"Error",e);
                    }
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                auto msg=QString::fromStdString(std::string(e.what()));
                QMetaObject::invokeMethod(this,[this,msg](){
                    QMessageBox::critical(this,"Internal error!",msg);
                });
            } 
        });
        QFutureWatcher<void>*watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return;
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); }); });
}
void SchoolApp::CreateCombinedExam(QVBoxLayout *v_layout)
{
    while (v_layout->count() > 1)
    {
        QLayoutItem *item = v_layout->takeAt(1);
        if (QWidget *widget = item->widget())
        {
            widget->deleteLater();
        }
        else if (QLayout *childlayout = item->layout())
        {
            while (QLayoutItem *childitem = childlayout->takeAt(0))
            {
                if (QWidget *childwidget = childitem->widget())
                {
                    childwidget->deleteLater();
                }
                delete childitem;
            }
        }
        delete item;
    }

    QLabel *Examnamelabel = new QLabel("Enter the Assessment name:");
    QLineEdit *Examnameinput = new QLineEdit();
    Examnameinput->setMaximumWidth(200);
    Examnameinput->setPlaceholderText("ENDTERM COMBINED");
    Examnameinput->setFocus();
    QLabel *currenttermlabel = new QLabel("Current Term:");
    auto *currenttermcombo = new QComboBox();
    currenttermcombo->addItems({"--select--", "1", "2", "3"});
    currenttermcombo->setCurrentIndex(0);
    auto Examnamehbox = new QHBoxLayout();
    Examnamehbox->addWidget(Examnamelabel);
    Examnamehbox->addWidget(Examnameinput);
    Examnamehbox->addWidget(currenttermlabel);
    Examnamehbox->addWidget(currenttermcombo);
    Examnamehbox->addStretch();
    v_layout->addLayout(Examnamehbox);

    auto *examperiodtitle = new QPlainTextEdit("Enter the period for the assessments:");
    examperiodtitle->setMaximumHeight(50);
    examperiodtitle->setReadOnly(true);
    v_layout->addWidget(examperiodtitle);

    QLabel *c_termlabel = new QLabel("Select Term");
    QComboBox *c_termcombo = new QComboBox();
    c_termcombo->setMaximumWidth(70);
    c_termcombo->addItems({"--select--", "1", "2", "3"});
    c_termcombo->setCurrentIndex(0);
    auto c_termhbox = new QHBoxLayout();
    c_termhbox->addWidget(c_termlabel);
    c_termhbox->addWidget(c_termcombo);
    c_termhbox->addStretch();
    v_layout->addLayout(c_termhbox);

    QLabel *c_yearlabel = new QLabel("Select the year:");
    QComboBox *c_yearcombo = new QComboBox();
    int currentYear = QDate::currentDate().year();
    for (int i = currentYear; i >= currentYear - 4; --i)
    {
        c_yearcombo->addItem(QString::number(i));
    }
    c_yearcombo->setMaximumWidth(70);
    c_yearcombo->setCurrentIndex(0);
    QPushButton *c_findexamsbtn = new QPushButton("Find Assessments");
    auto c_yearhbox = new QHBoxLayout();
    c_yearhbox->addWidget(c_yearlabel);
    c_yearhbox->addWidget(c_yearcombo);
    c_yearhbox->addWidget(c_findexamsbtn);
    c_yearhbox->addStretch();
    v_layout->addLayout(c_yearhbox);

    auto *c_examslistlabel = new QLabel("Select the Assessments below to combine and their weights:");
    v_layout->addWidget(c_examslistlabel);

    connect(c_findexamsbtn, &QPushButton::clicked, this, [=, this]()
            {
        if (!examrowlayout_tracker.isEmpty())
        {
            for (auto *item : examrowlayout_tracker)
            {
                v_layout->removeItem(item);

                while (QLayoutItem *itemchild = item->takeAt(0))
                {
                    if (QWidget *widget = itemchild->widget())
                        widget->deleteLater();

                    delete itemchild;
                }

                delete item;
            }
        }

        examrowlayout_tracker.clear();
        combinedexam_tracker.clear();

        if(exammodel->rowCount()==0)return;
        int examyear=c_yearcombo->currentText().toInt();
        auto termtext=c_termcombo->currentText();
        int examterm=0;
        if(termtext!="--select--"){
            examterm=termtext.toInt();
        }
        int index=6;

        for(int i=0;i<exammodel->rowCount();++i){
            const auto& assess=exammodel->getExamAt(i);
            if(examterm!=0){
                if(assess.term()!=examterm)continue;

                auto* c_examcheckbox=new QCheckBox(QString::fromStdString(assess.exam_name()));
                auto* c_weightlabel=new QLabel("Weight");
                auto* c_weightinput=new QLineEdit();
                c_weightinput->setPlaceholderText("50%");
                c_weightinput->setMaximumWidth(50);
                auto *examrowhbox=new QHBoxLayout();
                examrowhbox->addWidget(c_examcheckbox);
                examrowhbox->addWidget(c_weightlabel);
                examrowhbox->addWidget(c_weightinput);
                examrowhbox->addStretch();

                combinedexam_tracker[c_examcheckbox]=c_weightinput;
                examrowlayout_tracker.push_back(examrowhbox);
                v_layout->insertLayout(index++,examrowhbox);
            }else{
                if(assess.year()!=examyear)continue;

                auto* c_examcheckbox=new QCheckBox(QString::fromStdString(assess.exam_name()));
                auto* c_weightlabel=new QLabel("Weight");
                auto* c_weightinput=new QLineEdit();
                c_weightinput->setPlaceholderText("50%");
                c_weightinput->setMaximumWidth(50);
                auto *examrowhbox=new QHBoxLayout();
                examrowhbox->addWidget(c_examcheckbox);
                examrowhbox->addWidget(c_weightlabel);
                examrowhbox->addWidget(c_weightinput);
                examrowhbox->addStretch();

                combinedexam_tracker[c_examcheckbox]=c_weightinput;
                examrowlayout_tracker.push_back(examrowhbox);
                v_layout->insertLayout(index++,examrowhbox);
            }

        } });
    auto *c_gradeslabel = new QPlainTextEdit("Select grades for the combined Assessments:");
    c_gradeslabel->setReadOnly(true);
    c_gradeslabel->setMaximumHeight(50);
    v_layout->addWidget(c_gradeslabel);

    if (grademodel->rowCount() > 0)
    {
        combinedexam_grades.clear();
        for (int i = 0; i < grademodel->rowCount(); ++i)
        {
            const auto &grade = grademodel->getGradeAt(i);
            auto *c_gradecheckbox = new QCheckBox(QString::fromStdString(grade.name()));
            combinedexam_grades.push_back(c_gradecheckbox);
            v_layout->addWidget(c_gradecheckbox);
        }
    }

    auto *savebtn = new QPushButton("create");
    auto *backbtn = new QPushButton("back");
    auto *btnhbox = new QHBoxLayout();
    btnhbox->addWidget(savebtn);
    btnhbox->addWidget(backbtn);

    v_layout->addLayout(btnhbox);
    v_layout->addStretch();

    connect(backbtn, &QPushButton::clicked, this, [=, this]()
            {
        stack->setCurrentWidget(exampage);
        combinedexam_grades.clear();
        combinedexam_tracker.clear(); });
    connect(savebtn, &QPushButton::clicked, this, [=, this]()
            {
                QString ex_name = Examnameinput->text().trimmed();

                int current_year = QDate::currentDate().year();
                auto termtext = currenttermcombo->currentText();
                if (termtext == "--select--")
                {
                    QMessageBox::warning(this, "Term!", "Select the current term");
                    return;
                }
                std::string exam_name=(ex_name+" ("+termtext+", "+QString::number(current_year)+")").toStdString();
                int current_term = termtext.toInt();
                if (combinedexam_tracker.isEmpty())
                {
                    QMessageBox::warning(this, "No Assessements", "There are no previous Assessments available!");
                    return;
                }
                School::AddCombinedExamRequest request;
                for (const auto &item: combinedexam_tracker.asKeyValueRange())
                {
                    if (!item.first->isChecked())
                        continue;
                    auto *selected_exam = request.add_exams();
                    std::string s_exam=item.first->text().toStdString();
                    selected_exam->set_exam_name(s_exam);
                    QString weight = item.second->text();

                    selected_exam->set_weight(weight.toInt());
                }
                if (request.exams_size() <= 1)
                {
                    QMessageBox::warning(this, "Not Selected", "Please, Select at least two Assessements to combine");
                    return;
                }

                auto *selected_grades = request.add_grades();
                if (!combinedexam_grades.isEmpty())
                {
                    for (const auto &item : combinedexam_grades)
                    {
                        if (!item->isChecked())
                            continue;
                        selected_grades->set_grade(item->text().toStdString());
                        selected_grades->set_full_paper(false);
                    }
                }
                if (request.grades_size() == 0)
                {
                    QMessageBox::warning(this, "Grades Empty", "Select at least one grade");
                    return;
                }
                request.set_term(current_term);
                request.set_year(current_year);
                request.set_combined_exam(true);
                request.set_analysed(false);
                request.set_combinedexam_name(exam_name);
                std::string s_id=currentUser.school_id.toStdString();
                request.set_school_id(s_id);

        [[maybe_unused]] QFuture<void> future = QtConcurrent::run([=, this]()
        {
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string response=client.AddCombinedExam(request,user);

                QMetaObject::invokeMethod(this,[=,this](){
                    auto msg=QString::fromStdString(response);
                    QMessageBox::information(this,"created",msg);
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error&e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please, check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please, try again later");
                    } 
                    else {
                    QMessageBox::critical(this,"Error",e);
                    }
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                auto msg=QString::fromStdString(std::string(e.what()));
                QMetaObject::invokeMethod(this,[this,msg](){
                    QMessageBox::critical(this,"Internal error!",msg);
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::critical(this,"Error","Unexpected occurred, kindly try again!");
                },Qt::QueuedConnection);
            } 
        }); });
}

void SchoolApp::buildmygradespage()
{
    mygradepage = new QWidget();
    mygradepage->setStyleSheet(setpagestyle());

    mygradevlayout = new QVBoxLayout(mygradepage);
    mygradevlayout->setSpacing(10);

    scorepage = new QWidget();
    scorepage->setStyleSheet(setpagestyle());
    scorepage->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    if (stack->indexOf(scorepage) == -1)
    {
        stack->addWidget(scorepage);
    }
    enterscorelayout = new QVBoxLayout(scorepage);
    enterscorelayout->setSpacing(6);

    PopulateMyGradesPage();
}
void SchoolApp::PopulateMyGradesPage()
{
    // Clear old UI
    QLayoutItem *item;

    while ((item = mygradevlayout->takeAt(0)) != nullptr)
    {
        if (item->widget())
        {
            item->widget()->deleteLater();
        }

        if (item->layout())
        {
            QLayout *layout = item->layout();

            while (QLayoutItem *child = layout->takeAt(0))
            {
                if (child->widget())
                    child->widget()->deleteLater();

                delete child;
            }

            delete layout;
        }

        delete item;
    }

    templayouts.clear();

    QPushButton *backbtn = new QPushButton("back");
    QLabel *title = new QLabel("Add score(s)/edit scores here:");

    mygradevlayout->addWidget(title);
    title->setMaximumHeight(40);

    if (currentUser.loggedin)
    {
        std::map<QString, int> exam_papers;
        if (school_details.category == "SECONDARY")
        {
            exam_papers = {
                {"English", 3},
                {"Kiswahili", 3},
                {"Mathematics", 2},
                {"Biology", 3},
                {"Physics", 3},
                {"Chemistry", 3},
                {"History and Government", 2},
                {"Geography", 2},
                {"Christian Religious Education", 2},
                {"Agriculture", 2},
                {"Business Studies", 2}};
        }
        else
        {
            exam_papers = {
                {"English", 2},
                {"Kiswahili", 2},
                {"Mathematics", 1},
                {"Integrated Science", 2},
                {"Social Studies", 1},
                {"Christian Religious Education", 1},
                {"Creative Arts & Sports", 1},
                {"Pre-technical Studies", 1},
                {"Agriculture", 1},
                {"Agriculture & Nutrition", 1}};
        }

        if (teachermodel->rowCount() <= 0)
            LoadTeachers();

        int t_index = teachermodel->getTeacherByCode(currentUser.teachercode);

        if (t_index < 0)
            return;

        const Teacher &tr = teachermodel->getTeacherAt(t_index);

        std::vector<std::pair<std::string, std::string>> grd_subj;

        for (const auto &gr : tr.grade_subs())
        {
            grd_subj.emplace_back(gr.grade(), gr.subject());
        }

        std::sort(grd_subj.begin(), grd_subj.end(), [](const auto &a, const auto &b)
                  { return a.first < b.first; });

        if (grademodel->rowCount() == 0)
            LoadGrades();

        for (const auto &grd : grd_subj)
        {
            bool found_exam = false;

            auto paper = QString::fromStdString(grd.second);

            QString exam = "";

            int idx = grademodel->getGradeByName(grd.first);

            if (idx < 0)
                continue;

            const Return_Grade &sgrade = grademodel->getGradeAt(idx);

            bool full_paper = false;

            for (const auto &ass : sgrade.exams())
            {
                if (!ass.analysed())
                {
                    found_exam = true;
                    full_paper = ass.full_paper();
                    exam = QString::fromStdString(ass.exam_name());
                    break;
                }
            }

            if (!found_exam)
                continue;

            if (exam.isEmpty())
                continue;

            if (full_paper)
            {
                auto it = exam_papers.find(paper);

                int count = 0;

                if (it != exam_papers.end())
                {
                    count = it->second;
                }

                std::string gradein = grd.first;

                QLabel *gradlabel =
                    new QLabel(QString::fromStdString(gradein));

                QLabel *sublabel =
                    new QLabel(QString::fromStdString(grd.second));
                gradlabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
                sublabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

                std::string subj = grd.second;

                std::vector<std::pair<QPushButton *, QPushButton *>> buttons;

                QHBoxLayout *hadd_layout = new QHBoxLayout();

                for (int i = 1; i <= count; ++i)
                {
                    QString btn = "pp" + QString::number(i);

                    auto *addbtn = new QPushButton(btn);
                    auto *viewbtn = new QPushButton("view");

                    QVBoxLayout *vadd_layout = new QVBoxLayout();

                    vadd_layout->addWidget(addbtn);
                    vadd_layout->addWidget(viewbtn);

                    buttons.emplace_back(addbtn, viewbtn);

                    hadd_layout->addLayout(vadd_layout);
                }

                auto *hbox_layout = new QHBoxLayout();

                hbox_layout->addWidget(gradlabel);
                hbox_layout->addWidget(sublabel);
                hbox_layout->addLayout(hadd_layout);
                hbox_layout->addStretch();

                mygradevlayout->addLayout(hbox_layout);
                int pp = 1;
                for (auto &bn : buttons)
                {
                    connect(bn.first, &QPushButton::clicked, this, [this, subj, exam, gradein, full_paper, pp]()
                            {
                                stack->setCurrentWidget(scorepage);

                                std::string exam_name =exam.toStdString();

                                LearnersListperGrade t_learners =GetSubjectLearners(currentUser.teachercode,subj,gradein,exam_name,full_paper,pp);

                                EnterMarks(t_learners,gradein,subj,exam_name,pp,full_paper); });

                    connect(bn.second, &QPushButton::clicked, this, [this, subj, gradein, exam, full_paper, pp]()
                            {
                                std::string exam_name =exam.toStdString();

                                LearnersListperGrade t_learners =GetSubjectLearners(currentUser.teachercode,subj,gradein,exam_name,full_paper,pp);

                                stack->setCurrentWidget(scorepage);

                                EditingMarks(t_learners,subj,exam_name,pp,full_paper); });

                    ++pp;
                }
            }
            else
            {
                std::string gradein = grd.first;

                QLabel *gradlabel = new QLabel(QString::fromStdString(gradein));

                QLabel *sublabel = new QLabel(QString::fromStdString(grd.second));

                sublabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
                gradlabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

                auto *addscorebtn = new QPushButton("add scores");

                auto *editbtn = new QPushButton("edit/view");

                addscorebtn->setMaximumWidth(100);
                auto *hbox = new QHBoxLayout();
                std::string subj = grd.second;

                hbox->addWidget(gradlabel);
                hbox->addWidget(sublabel);
                hbox->addWidget(addscorebtn);
                hbox->addWidget(editbtn);
                hbox->addStretch();

                mygradevlayout->addLayout(hbox);

                templayouts.push_back(hbox);

                connect(addscorebtn, &QPushButton::clicked, this, [this, subj, gradein, exam]()
                        {
                            stack->setCurrentWidget(scorepage);

                            std::string exam_name =exam.toStdString();

                            LearnersListperGrade t_learners =GetSubjectLearners(currentUser.teachercode,subj,gradein,exam_name);

                            EnterMarks(t_learners,gradein,subj,exam_name); });

                connect(editbtn, &QPushButton::clicked, this, [this, subj, gradein, exam]()
                        {
                            std::string exam_name =exam.toStdString();
                            LearnersListperGrade t_learners =GetSubjectLearners(currentUser.teachercode,subj,gradein,exam_name);
                            stack->setCurrentWidget(scorepage);
                            EditingMarks(t_learners,subj,exam_name); });
            }
        }
    }

    mygradevlayout->addWidget(backbtn);
    mygradevlayout->addStretch();

    connect(backbtn, &QPushButton::clicked, this, [this]()
            {
                templayouts.clear();

            if (isAdmin())
            {
                stack->setCurrentWidget(exampage);
            }
            else
            {
                stack->setCurrentWidget(homepage);
            } });
}

void SchoolApp::builddownloadpage()
{
    examdownloadpage = new QWidget();
    examdownloadpage->setStyleSheet(setpagestyle());
    QVBoxLayout *downloadvlayout = new QVBoxLayout(examdownloadpage);

    auto title = new QPlainTextEdit("You can download meritlist analysis and Learner's assessment report here");
    title->setMaximumHeight(60);
    title->setReadOnly(true);

    QLabel *gradelabel = new QLabel("Select grade:");
    QComboBox *gradecombo = new QComboBox();
    gradecombo->addItem("--select--");
    auto *gradehbox = new QHBoxLayout();
    gradehbox->addWidget(gradelabel);
    gradehbox->addWidget(gradecombo);
    gradehbox->addStretch();

    QLabel *examlabel = new QLabel("Select Exam:");
    examlabel->setMaximumWidth(200);
    QComboBox *examcombo = new QComboBox();
    examcombo->addItem("--select--");
    examcombo->setMaximumWidth(150);
    auto *examhbox = new QHBoxLayout();
    examhbox->addWidget(examlabel);
    examhbox->addWidget(examcombo);

    auto *meritlabel = new QLabel("Download Analysed MeritList");
    auto *meritlistbtn = new QPushButton("MeritList");
    meritlistbtn->setEnabled(false);
    auto *merithbox = new QHBoxLayout();
    merithbox->addWidget(meritlabel);
    merithbox->addWidget(meritlistbtn);
    merithbox->addStretch();

    auto *reportlabel = new QLabel("Generate learners' academic reportcards");
    auto *reportbtn = new QPushButton("download");
    auto *reporthbox = new QHBoxLayout();
    reporthbox->addWidget(reportlabel);
    reporthbox->addWidget(reportbtn);
    reporthbox->addStretch();
    if (!isStatusActive())
    {
        reportbtn->setEnabled(false);
        meritlistbtn->setEnabled(false);
    }

    downloadvlayout->addWidget(title);
    downloadvlayout->addLayout(gradehbox);
    downloadvlayout->addLayout(examhbox);
    downloadvlayout->addLayout(reporthbox);
    downloadvlayout->addLayout(merithbox);
    downloadvlayout->addStretch();

    auto *backbtn = new QPushButton("back");
    downloadvlayout->addWidget(backbtn);
    downloadvlayout->addStretch();

    if (grademodel->rowCount() <= 0)
        LoadGrades();
    gradecombo->setModel(grademodel);

    connect(gradecombo, &QComboBox::currentTextChanged, this, [this, examcombo, reportbtn, meritlistbtn](const QString &text)
            {
        if(text=="--select--")return;
        examcombo->clear();
        examcombo->addItem("--select--");
        reportbtn->setEnabled(false);
        meritlistbtn->setEnabled(false);

        int idx=grademodel->getGradeByName(text.toStdString());
        const Return_Grade& grd=grademodel->getGradeAt(idx);
        for(const auto& item:grd.exams()){
            if(item.analysed()){
                examcombo->addItem(QString::fromStdString(item.exam_name()));
            }
        } 
        examcombo->setCurrentIndex(0); });
    connect(examcombo, &QComboBox::currentTextChanged, this, [this, reportbtn, meritlistbtn](const QString &text)
            {
        bool valid=(text!="--select--");
        reportbtn->setEnabled(valid);
        meritlistbtn->setEnabled(valid); });

    connect(meritlistbtn, &QPushButton::clicked, this, [this, gradecombo, examcombo, meritlistbtn, reportbtn]()
            {
                if (!isStatusActive())
                {
                    return;
                }
                meritlistbtn->setEnabled(false);
                reportbtn->setEnabled(false);
                auto grade = gradecombo->currentText().toStdString();
                auto exam = examcombo->currentText().toStdString();
                if (grade == "--select--" || exam == "--select--")
                {
                    QMessageBox::warning(this, "empty field", "Grade and Exam fields aree required!");
                    meritlistbtn->setEnabled(true);
                    reportbtn->setEnabled(true);
                    return;
                }
                int index = grademodel->getGradeByName(grade);
                const Return_Grade &grd = grademodel->getGradeAt(index);
                MeritListModel *model = new MeritListModel(this, school_details.category.toStdString());
                model->setGrade(grd);
                model->setExam(exam);
                auto file = QString::fromStdString(grd.name()) + "|" + QString::fromStdString(exam);
                std::vector<std::pair<int, std::string>> subject_order;
                for (const auto &item : grd.subjects())
                {
                    subject_order.emplace_back(item.code(), item.subject());
                }
                bool full_paper = false;
                bool combinedexam=false;
                std::vector<School::exam_weight>exams_to_combine={};
                for (const auto &item : grd.exams())
                {
                    if (item.exam_name() == exam)
                    {
                        full_paper = item.full_paper();
                        combinedexam=item.combined_exam();
                        if(combinedexam){
                            for(const auto& exa:item.combinedexams()){
                                School::exam_weight ele;
                                ele.set_exam_name(exa.exam_name());
                                ele.set_weight(exa.weight());
                                exams_to_combine.push_back(ele);
                            }
                        }
                        break;
                    }
                }
                
                if(combinedexam){
                    for(auto& ele_exa:exams_to_combine){
                        for(const auto &item : grd.exams()){
                            if(ele_exa.exam_name()==item.exam_name()){
                                bool full=item.full_paper();
                                ele_exa.set_full_paper(item.full_paper());
                                break;
                            };
                           
                        }
                    }
                }
                model->SetSubjectOrder(subject_order);
                QProgressDialog *progress = new QProgressDialog("Generating Excel...", QString(), 0, 0, this);
                progress->setWindowTitle("Please wait");
                progress->setWindowModality(Qt::ApplicationModal);
                progress->setCancelButton(nullptr);
                progress->setMinimumDuration(0);
                progress->show();
                LoadStudentsScores(grade, exam, model, full_paper, [=, this](bool success)
                                   {
            if(!success){
                progress->close();
                progress->deleteLater();
                QMessageBox::warning(this,"Failed!","Failed to load students' scores");
                return;
            }
            progress->close();
            progress->deleteLater();
            exporttoExcel(model,file);
            meritlistbtn->setEnabled(true);
            reportbtn->setEnabled(true);
            gradecombo->setCurrentIndex(0); },exams_to_combine); });

    connect(reportbtn, &QPushButton::clicked, this, [this, reportbtn, gradecombo, meritlistbtn, examcombo]()
            {
        if (!isStatusActive())
            return;
        reportbtn->setEnabled(false);
        meritlistbtn->setEnabled(false);
        MeritListModel *studentmodel = new MeritListModel(this, school_details.category.toStdString());
        std::string assmnt = examcombo->currentText().toStdString();

        auto gradename = gradecombo->currentText().toStdString();
        if (assmnt == "--select--" || gradename == "--select--")
        {
            QMessageBox::warning(this, "Selection Error", "Please select a grade and exam!");
            reportbtn->setEnabled(true);
            meritlistbtn->setEnabled(true);
            return;
        }
        int grdidx = grademodel->getGradeByName(gradename);
        Return_Grade grd = grademodel->getGradeAt(grdidx);
        bool analysed = false;
        bool full = false;
        bool combinedexam = false;
        std::vector<School::exam_weight> exams_to_combine = {};
        for (const auto &exa : grd.exams())
        {
            if (assmnt == exa.exam_name() && exa.analysed())
            {
                analysed = true;
                full = exa.full_paper();
                combinedexam = exa.combined_exam();
                if (combinedexam)
                {
                    for (const auto &exa_el : exa.combinedexams())
                    {
                        School::exam_weight ele;
                        ele.set_exam_name(exa_el.exam_name());
                        ele.set_weight(exa_el.weight());
                        exams_to_combine.push_back(ele);
                    }
                }
                break;
            }
        }
        if (!analysed)
        {
            QMessageBox::warning(this, "failed", "reportcards are not available, assessment analysis still pending!");
            reportbtn->setEnabled(true);
            meritlistbtn->setEnabled(true);
            return;
        }
        if (combinedexam)
        {
            for (auto &ele_exa : exams_to_combine)
            {
                for (const auto &item : grd.exams())
                {
                    if (ele_exa.exam_name() == item.exam_name())
                    {
                        ele_exa.set_full_paper(item.full_paper());
                        break;
                    }
                }
            }
        }
        TermDates t_dated = {};
        auto term_dates = QMessageBox::question(this, "Term Dates", "Would you like to include the term dates in the report?",
                                                QMessageBox::Yes | QMessageBox::No);
        if (term_dates == QMessageBox::Yes)
        {
            t_dated.closing_date = QInputDialog::getText(this, "Closing Date", "Enter the closing date for the term (e.g. 30th March 2024):",
                                                         QLineEdit::Normal, "");
            t_dated.start_date = QInputDialog::getText(this, "Start Date", "Enter the opening date for the term (e.g. 6th Jan 2024):",
                                                       QLineEdit::Normal, "");
            t_dated.include_dates=true;
        }
            auto rank=QMessageBox::question(this,"Rankings","Would you like to include ranking in the report?",
                QMessageBox::Yes|QMessageBox::No);
            if(rank==QMessageBox::Yes){
                t_dated.show_rank=true;
            }

            QProgressDialog *progress = new QProgressDialog("Generating reports...", QString(), 0, 0, this);
            progress->setWindowTitle("Please wait");
            progress->setWindowModality(Qt::ApplicationModal);
            progress->setCancelButton(nullptr);
            progress->setMinimumDuration(0);
            progress->show();

            LoadStudentsScores(grd.name(), assmnt, studentmodel, full, [=, this](bool success)
                               {
            if(!success){
                progress->close();
                progress->deleteLater();
                return;
            }
            int total=studentmodel->rowCount();
            if(total==0){
                QMessageBox::warning(this,"No data","No students found for the selected grade and assessment!");
                reportbtn->setEnabled(true);
                meritlistbtn->setEnabled(true);
                return;
            }
            Return_Grade updatedgrd=grd;
            updatedgrd.set_total_learners(total);
            int count=0;
            for(int i=0;i<total;++i){
                const Studentmerit& student=studentmodel->getStudentAt(i);
                Generate_StudentReport(student,updatedgrd,assmnt,t_dated);
                count++;
            }
            progress->close();
            progress->deleteLater();
            QMessageBox::information(this,"complete","download is complete for "+QString::number(count)+" students");
            reportbtn->setEnabled(true);
            meritlistbtn->setEnabled(true); }, exams_to_combine);
        });
        connect(backbtn, &QPushButton::clicked, this, [this, gradecombo, examcombo]()
                {
        gradecombo->clear();
        examcombo->clear();examcombo->addItem("--select--");
        stack->setCurrentWidget(exampage); });
}

void SchoolApp::buildmanageexampage()
{
        manageexampage = new QWidget(this);
        manageexampage->setStyleSheet(setpagestyle());
        if (grademodel->rowCount() == 0)
            LoadGrades();
        if (grademodel->rowCount() == 0)
        {
            QMessageBox::information(this, "grades", "No grades found!");
            return;
        }
        auto *title = new QPlainTextEdit("Analyse the Assessment for various grades here:", manageexampage);
        title->setMaximumHeight(60);
        title->setReadOnly(true);
        mangeexamlayout = new QVBoxLayout(manageexampage);
        mangeexamlayout->addWidget(title);
        mangeexamlayout->setSpacing(10);
        // Add or Remove existing Exam from a grade
        QString examinfo = "Add or Remove Assessment from a grade by selecting the grade and exam and clicking the appropriate button. ";
        auto *add_removeexamlabel = new QPlainTextEdit(examinfo, manageexampage);
        add_removeexamlabel->setReadOnly(true);
        add_removeexamlabel->setMaximumHeight(80);

        auto *addexambtn = new QPushButton("Add");

        auto *addexamlabel = new QLabel("Select grade:");
        QComboBox *addexamgradecombo = new QComboBox();
        addexamgradecombo->setModel(grademodel);
        auto *selectexamlabel = new QLabel("Select Assessment:");
        QComboBox *addexamcombo = new QComboBox();
        addexamcombo->addItem("--select--");
        addexamcombo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        auto *addexamhbox = new QHBoxLayout();
        addexamhbox->addWidget(addexamlabel);
        addexamhbox->addWidget(addexamgradecombo);
        addexamhbox->addWidget(selectexamlabel);
        addexamhbox->addWidget(addexamcombo);
        addexamhbox->addWidget(addexambtn);
        addexamhbox->addStretch();

        connect(addexambtn, &QPushButton::clicked, this, [=, this]()
                {
       //disable buttons to prevent multiple clicks while processing
        addexambtn->setEnabled(false);

        QString grade=addexamgradecombo->currentText();
        QString exam=addexamcombo->currentText();
        if(grade=="--select--"||exam=="--select--"){
            QMessageBox::warning(this,"Selection","Please select both grade and assessment to add.");
            return;
            addexambtn->setEnabled(true);
        }
        int index=exammodel->getIndexByName(exam.toStdString());
        if(index<0)return;
        const School::Exam& exa=exammodel->getExamAt(index);
        int term=exa.term();
        bool full=exa.full_paper();
        [[maybe_unused]] QFuture<void>future=QtConcurrent::run([=,this](){
            try{
                std::string grdname=grade.toStdString();
                std::string examname=exam.toStdString();
                std::string s_id=currentUser.school_id.toStdString();
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                School::Role role=School::Role::TEACHER;
                if(isAdmin()){role=School::Role::ADMIN;}
                School::AddExamToGradeRequest request;
                request.set_schoolid(s_id);
                request.set_exam_name(examname);
                request.set_grade_name(grdname);
                request.set_role(role);
                request.set_term(term);
                request.set_full(full);
                auto reply=client.AddExamToGrade(request,user);
                
                QMetaObject::invokeMethod(this,[=,this](){
                    addexambtn->setEnabled(true);
                    addexamcombo->clear();addexamcombo->addItem("--select--");
                    //LoadGrades();
                    //PopulateMyGradesPage();
                    QMessageBox::information(this,"Success",QString::fromStdString(reply));
                });
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[=,this](){
                    QString me=QString::fromStdString(e.what());
                    if(me.contains("Connection timed out")||me.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(me.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    }
                    else {
                    QMessageBox::critical(this,"Error",me);}
                    addexambtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                auto msg=QString::fromStdString(std::string(e.what()));
                QMetaObject::invokeMethod(this,[=,this](){
                    QMessageBox::critical(this,"Internal error!",msg);
                    addexambtn->setEnabled(true);
                },Qt::QueuedConnection);
            } 
            catch(...){
                QMetaObject::invokeMethod(this,[=,this](){
                    QMessageBox::critical(this,"Error","An unknown error occurred while adding the assessment to the grade. Please try again.");
                    addexambtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
        }); });

        connect(addexamgradecombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [=, this]()
                {
            addexamcombo->clear();
            addexamcombo->addItem("--select--");
            int index=addexamgradecombo->currentIndex();
            if(index<0)return;
            const Return_Grade& grade=grademodel->getGradeAt(index);

            QStringList examsforgrade;
            for(const auto& item:grade.exams()){
                examsforgrade.append(QString::fromStdString(item.exam_name()));
            }
            
            for(int i=0;i<exammodel->rowCount();++i){
                const Exam& exam=exammodel->getExamAt(i);
                if(examsforgrade.contains(QString::fromStdString(exam.exam_name()))){
                    continue;
                }
                addexamcombo->addItem(QString::fromStdString(exam.exam_name()));
            } });

        QString info = "To pull back the analysed assessment, select the grade and exam and click the pull back button. This will allow you to edit the scores and re-analyze.";
        auto *pullback_label = new QPlainTextEdit(info, manageexampage);
        pullback_label->setReadOnly(true);

        QPushButton *pullbtn = new QPushButton("pull back");
        QLabel *s_grdlabel = new QLabel("Select grade:");
        QComboBox *grdcombo = new QComboBox();
        grdcombo->setModel(grademodel);
        QLabel *s_exmlabel = new QLabel("Select exam:");
        QComboBox *exmcombo = new QComboBox();
        connect(grdcombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, grdcombo, exmcombo]()
                {
        exmcombo->clear();
        int index=grdcombo->currentIndex();
        if(index<0)return;
        const Return_Grade& grade=grademodel->getGradeAt(index);
        for(const auto& exam:grade.exams()){
            if(exam.analysed()){
                exmcombo->addItem(QString::fromStdString(exam.exam_name()));
            }
        } });
        auto *gridbox = new QGridLayout();
        gridbox->addWidget(s_grdlabel, 0, 0);
        gridbox->addWidget(grdcombo, 0, 1);
        gridbox->addWidget(s_exmlabel, 1, 0);
        gridbox->addWidget(exmcombo, 1, 1);
        gridbox->addWidget(pullbtn, 2, 0, 1, 2, Qt::AlignCenter);
        connect(pullbtn, &QPushButton::clicked, this, [this, grdcombo, exmcombo]()
                {
        QString grade=grdcombo->currentText().trimmed();
        QString exam=exmcombo->currentText().trimmed();
        grdcombo->setCurrentIndex(-1);
        if(grade.isEmpty()||exam.isEmpty()){
            QMessageBox::warning(this,"Selection","Please select both grade and exam to pull back.");
            return;
        }
        std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
        std::string s_id=currentUser.school_id.toStdString();
        QFuture<void>future=QtConcurrent::run([this,grade,exam,user,s_id](){
            try{
                auto grdname=grade.toStdString();
                auto examname=exam.toStdString();
                client.setExamAnalyzed(grdname,examname,false,s_id,user);
                QMetaObject::invokeMethod(this,[this](){
                    LoadGrades();
                    LoadTeachers();
                });
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::critical(this,"Error","Failed to connect. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::critical(this,"Error","Server is currently unavailable, please try again later");
                    }
                    else {
                    QMessageBox::critical(this,"Error",e);}
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                auto msg=QString::fromStdString(std::string(e.what()));
                QMetaObject::invokeMethod(this,[this,msg](){
                    QMessageBox::critical(this,"Internal error!",msg);
                },Qt::QueuedConnection);
            } 
            catch(...){
                QMetaObject::invokeMethod(this,[this](){
                QMessageBox::critical(this,"Error","Unexpected error occured!");
                },Qt::QueuedConnection);
             }
        });
        QFutureWatcher<void>*watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return;
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });

        examlayouttracker.clear();
        for (int i = 0; i < grademodel->rowCount(); ++i)
        {
            const Return_Grade &grade = grademodel->getGradeAt(i);
            for (const auto &exam_item : grade.exams())
            {
                if (exam_item.analysed())
                    continue;
                setAssessmentAnalysis(grade.name(), exam_item.exam_name());
            }
        }

        mangeexamlayout->addWidget(add_removeexamlabel);
        mangeexamlayout->addLayout(addexamhbox);

        pullback_label->setMaximumHeight(80);
        mangeexamlayout->addWidget(pullback_label);
        mangeexamlayout->addLayout(gridbox);
        QPushButton *backbtn = new QPushButton("back", manageexampage);
        mangeexamlayout->addWidget(backbtn);
        mangeexamlayout->addStretch();
        connect(backbtn, &QPushButton::clicked, this, [this]()
                {
        stack->setCurrentWidget(exampage);
        examlayouttracker.clear(); });
}
void SchoolApp::setAssessmentAnalysis(const std::string &grade, const std::string &exam)
{
        QString labelText = QString::fromStdString(grade) + " " + QString::fromStdString(exam);

        QPushButton *analyzebtn = new QPushButton("analyze", manageexampage);
        analyzebtn->setObjectName("analyzebtn");
        if (!isStatusActive())
        {
            analyzebtn->setEnabled(false);
        }

        QLabel *grade_exam = new QLabel(manageexampage);
        grade_exam->setText(labelText);

        QHBoxLayout *hexamlayout = new QHBoxLayout();
        hexamlayout->setSpacing(10);
        hexamlayout->addWidget(grade_exam);
        hexamlayout->addWidget(analyzebtn);
        hexamlayout->addStretch();

        examlayouttracker.push_back(hexamlayout);
        mangeexamlayout->addLayout(hexamlayout);

        QPointer<QPushButton> safeBtn = analyzebtn;

        connect(analyzebtn, &QPushButton::clicked, this, [this, grade, exam, safeBtn]()
                {
                if(!isStatusActive()){
                    QMessageBox::warning(this,"status inactive","subscription status expired, make payment to continue with analysis");
                    return;
                }
            if (!safeBtn) return;
            
            QTimer::singleShot(0, safeBtn, [safeBtn]() {
                if (safeBtn) {
                   safeBtn->setEnabled(false);
                   safeBtn->setText("Checking...");
                }
            });
            //Analyze the Combined Exams
            int index=grademodel->getGradeByName(grade);
            const auto& c_grade=grademodel->getGradeAt(index);
            bool combined=false;
            std::vector<std::string>examlist={};
            for(const auto& item:c_grade.exams()){
                if(item.exam_name()==exam){
                    combined=item.combined_exam();
                    if(item.combined_exam()){
                        for(const auto& ele:item.combinedexams()){
                            examlist.push_back(ele.exam_name());
                        }
                        
                    }
                    break;
                }
            }
            if(combined){
            bool not_analysed=false;
            std::string ass_name="";
            for(const auto& ele:examlist){
                for(const auto& it:c_grade.exams()){
                    if(it.exam_name()==ele){
                        not_analysed=it.analysed();
                        ass_name=ele;
                        if(it.analysed())
                        break;
                    }
                }         
            }
            if(!not_analysed){
                QTimer::singleShot(0,safeBtn,[this,ass_name=QString::fromStdString(ass_name),safeBtn](){
                    QString text=ass_name+" has not been analysed. Analyse it to proceed!";
                    QMessageBox::warning(this,"Not Analysed",text);
                    safeBtn->setEnabled(true);
                    safeBtn->setText("analyze");
                });
                return;
            }
        }else{
            bool loaded=isallsubjectsLoaded(grade, exam);
            if(!loaded){
                QTimer::singleShot(0, safeBtn, [safeBtn]() {
                if (safeBtn) {
                   safeBtn->setEnabled(true);
                   safeBtn->setText("analyze");
                }
            });
               return;
            }
        }
            try{
            std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string s_id=currentUser.school_id.toStdString();
                client.setExamAnalyzed(grade,exam,true,s_id,user);
                QTimer::singleShot(0,safeBtn,[safeBtn,this](){
                    if (safeBtn) {
                    safeBtn->setText("Analyzed");
                    safeBtn->setEnabled(false);
                    LoadGrades();
                    LoadExams();
                    LoadTeachers();
                    
                  }
                });
            }
            catch(const std::runtime_error& e){
                auto error_msg=QString::fromStdString(e.what());
                QTimer::singleShot(0, safeBtn, [safeBtn,error_msg]() {
                if (safeBtn) {
                   safeBtn->setEnabled(true);
                   safeBtn->setText("analyze");
                }
                if(error_msg.contains("Connection timed out")||error_msg.contains("failed to connect")){
                    QMessageBox::critical(nullptr,"Error","Failed to connect. Please check your internet connection and try again.");
                }else if(error_msg.contains("No suitable servers found")){
                    QMessageBox::critical(nullptr,"Error","Server is currently unavailable, please try again later");
                }
                else {
                    QMessageBox::critical(nullptr,"Error",error_msg);
                }
             });
            }
            catch(const std::exception& e){
                QTimer::singleShot(0, safeBtn, [this,safeBtn,e]() {              
                   if (safeBtn) {
                   safeBtn->setEnabled(true);                   
                   safeBtn->setText("analyze");
                   QMessageBox::critical(this,"Internal error",QString::fromStdString(std::string(e.what())));
                }
              });
            }
            catch(...){
                    QTimer::singleShot(0, safeBtn, [this,safeBtn]() {              
                    if (safeBtn) {
                    safeBtn->setEnabled(true);                   
                    safeBtn->setText("analyze");
                    }
                QMessageBox::critical(this,"Error","Unexpected erros");
             });
        } });
}

LearnersListperGrade SchoolApp::GetSubjectLearners(int code, const std::string &subj, const std::string &grade, const std::string &exam, bool full_paper, int pp)
{
        LearnersListperGrade students{};
        try
        {
            std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
            std::string s_id = currentUser.school_id.toStdString();
            students = client.LearnersListforSubject(code, subj, grade, exam, s_id, user, full_paper, pp);
        }
        catch (const std::runtime_error &e)
        {
            QString msg = QString::fromStdString(e.what());
            if (msg.contains("Connection timed out") || msg.contains("failed to connect"))
            {
                QMessageBox::critical(this, "runtime error", QString::fromStdString(e.what()));
            }
            else if (msg.contains("No suitable servers found"))
            {
                QMessageBox::critical(this, "runtime error", "Server is currently unavailable, please try again later");
            }
            else
            {
                QMessageBox::critical(this, "runtime error", msg);
            }
        }
        catch (const std::exception &e)
        {
            auto msg = QString::fromStdString(std::string(e.what()));
            QMessageBox::critical(this, "internal error", msg);
        }
        catch (...)
        {
            QMessageBox::critical(this, "Error", "Unexpected error occured!");
        }
        return students;
}

void SchoolApp::EnterMarks(const LearnersListperGrade &learners, const std::string &gradein, const std::string &subject, const std::string &exam,
                           int pp, bool full)
{
        clearlayout(enterscorelayout);
        inputscore_tracker.clear();
        auto subname = QString::fromStdString(subject);
        QLabel *examsublabel = new QLabel("Enter " + subname + "'s scores for:" + QString::fromStdString(exam));
        enterscorelayout->addWidget(examsublabel);
        examsublabel->setMaximumHeight(40);
        std::vector<School::studentforteacher> all_students;
        all_students.reserve(learners.students_size());
        for (const auto &st : learners.students())
        {
            all_students.push_back(st);
        }
        std::sort(all_students.begin(), all_students.end(), [](const auto &a, const auto &b)
                  {
        std::string upi_a;
        std::string upi_b;
        for(const auto&ch:a.upi()){
            if(std::isdigit(ch))upi_a+=ch;
        }
        for(const auto& ch:b.upi()){
            if(std::isdigit(ch))upi_b+=ch;
        }
        long long num_a=upi_a.empty()? 0:std::stoll(upi_a);
        long long num_b=upi_b.empty()? 0:std::stoll(upi_b);
        return num_a<num_b; });

        auto *maxscore = new QLabel("Input the maximum score for this Assessment: ");
        QLineEdit *inputmaxscore = new QLineEdit();
        inputmaxscore->setValidator(new QIntValidator(1, 500));
        inputmaxscore->setMaximumWidth(50);
        auto *hmaxbox = new QHBoxLayout();
        hmaxbox->addWidget(maxscore);
        hmaxbox->addWidget(inputmaxscore);
        hmaxbox->addStretch();
        enterscorelayout->addLayout(hmaxbox);

        QPushButton *save = new QPushButton("save");
        QPushButton *exit = new QPushButton("exit");
        auto *hlayout = new QHBoxLayout();

        hlayout->addWidget(save);
        hlayout->addWidget(exit);
        auto *header = new QHBoxLayout();
        header->addWidget(new QLabel("UPI NO:"));
        header->addWidget(new QLabel("LEARNER'S NAME"));
        header->addWidget(new QLabel("MARKS"));
        header->addStretch();

        enterscorelayout->addLayout(header);
        // enterscorelayout->addStretch();

        for (const auto &st : all_students)
        {
            if (st.score() >= 0)
                continue;

            QLabel *upilabel = new QLabel(QString::fromStdString(st.upi()));
            upilabel->setMaximumWidth(110);
            QLabel *namelabel = new QLabel(QString::fromStdString(st.student_name()));
            namelabel->setMaximumWidth(200);
            QLineEdit *score = new QLineEdit();

            QDoubleValidator *validate = new QDoubleValidator(0, 100, 1);
            validate->setNotation(QDoubleValidator::StandardNotation);
            score->setValidator(validate);
            score->setMaximumWidth(80);
            score->setPlaceholderText("Enter marks");
            score->setAlignment(Qt::AlignCenter);

            connect(score, &QLineEdit::editingFinished, this, [this, score, inputmaxscore]()
                    {
                    auto outoftext=inputmaxscore->text().trimmed();
                    if(outoftext.isEmpty()){
                        QMessageBox::warning(this,"Empty field","Please input the maximum score value first!");
                        return;
                    }
                    int outof=outoftext.toInt();
                    if(outof<=0){
                        QMessageBox::warning(this,"Invalid value","The maximum score value must be greater than zero!");
                        return;
                    }
            bool ok;
            double value=score->text().toDouble(&ok);
            if(ok){
                if(value>outof){
                    QMessageBox::warning(this,"Invalid score","The entered score exceeds the maximum score value!");
                    score->clear();
                    score->setFocus();
                    return;
                }
                score->setText(QString::number(value,'f',1));
            } });
            QHBoxLayout *hboxscore = new QHBoxLayout();
            hboxscore->addWidget(upilabel);
            hboxscore->addWidget(namelabel);
            hboxscore->addWidget(score);
            // hboxscore->addStretch();

            inputscore_tracker.emplace(st.upi(), ScoreRow{hboxscore, namelabel, score, upilabel});
            enterscorelayout->addLayout(hboxscore);
        }
        enterscorelayout->addLayout(hlayout);
        enterscorelayout->addStretch();
        connect(save, &QPushButton::clicked, this, [this, exit, save, exam, gradein, inputmaxscore, subject, full, pp]()
                {
                exit->setEnabled(false);
                save->setEnabled(false);
                int high_score = inputmaxscore->text().trimmed().toInt();
                if (high_score <= 0)
                {
                    QMessageBox::warning(this, "Empty field", "Please key in the maximum score value.");
                    exit->setEnabled(true);
                    save->setEnabled(true);
                    return;
                }
                
                saving_scores(exam, subject, high_score, pp, full,[=,this](bool saved){
                    if(saved){
                        setloadedSubject(gradein, exam, subject, full, pp);
                        save->setEnabled(true);
                        exit->setEnabled(true);
                    }else{
                        save->setEnabled(true);
                        exit->setEnabled(true);
                    }
                }); });
        connect(exit, &QPushButton::clicked, this, [this, exit, save]()
                {
       if(!inputscore_tracker.empty()) inputscore_tracker.clear();
        clearlayout(enterscorelayout);
        stack->setCurrentWidget(mygradepage); });
}
void SchoolApp::saving_scores(const std::string &exam, const std::string &subject, int max, int paper_number, bool full,
                              std::function<void(bool)> callback)
{
        if (inputscore_tracker.empty())
        {
            QMessageBox::warning(this, "Empty field", "No marks were entered!");
            callback(false);
            return;
        }
        Add_bulk_ScoreRequest ScoresTosave;
        std::vector<std::string> savedupis;
        if (full)
        {
            for (const auto &[supi, row] : inputscore_tracker)
            {
                QString text = row.score->text().trimmed();
                if (text.isEmpty())
                    continue;
                double input = text.toDouble();
                // double percent=(input/max)*100;
                int result = static_cast<int>(std::round(input));

                auto *learner_marks = ScoresTosave.add_mark();
                learner_marks->set_upi(supi);
                learner_marks->set_subject(subject);
                learner_marks->set_score(result);

                savedupis.push_back(supi);
            }
            ScoresTosave.set_full_paper(full);
            ScoresTosave.set_exam_name(exam);
            ScoresTosave.set_pp_no(paper_number);
            ScoresTosave.set_out_of(max);
        }
        else
        {
            for (const auto &[supi, row] : inputscore_tracker)
            {
                QString text = row.score->text().trimmed();
                if (text.isEmpty())
                    continue;
                double input = text.toDouble();
                double percent = (input / max) * 100;

                int result = static_cast<int>(std::round(percent));

                auto *learner_marks = ScoresTosave.add_mark();
                learner_marks->set_upi(supi);
                learner_marks->set_subject(subject);
                learner_marks->set_score(result);

                savedupis.push_back(supi);
            }
            ScoresTosave.set_exam_name(exam);
            ScoresTosave.set_full_paper(full);
            ScoresTosave.set_pp_no(paper_number);
            ScoresTosave.set_out_of(max);
        }

        if (ScoresTosave.mark_size() == 0)
        {
            QMessageBox::warning(this, "Empty", "No marks were entered!");
            callback(false);
            return;
        }
        ScoresTosave.set_school_id(currentUser.school_id.toStdString());
        QFuture<void> future = QtConcurrent::run([this, callback, savedupis, scores = std::move(ScoresTosave)]()
                                                 {
    try
        {
        std::string s_id = currentUser.school_id.toStdString();
        std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);

        bool all_saved = client.AddStudentScore(scores, s_id, user);
        QMetaObject::invokeMethod(this, [this,savedupis,callback, all_saved]()
            {
                if(all_saved){
                    int total_saved = savedupis.size();
                    QString save_msg = QString("All scores for %1 learners have been saved successfully.").arg(total_saved);

                    QMessageBox::information(this,"Saved",save_msg);
                    //remove the widgets whose scores were saved from the layout
                    for(const auto& upi:savedupis){
                        auto it=inputscore_tracker.find(upi);
                        if(it==inputscore_tracker.end()){
                            continue;
                        }
                        
                        ScoreRow& srow=it->second;
                        enterscorelayout->removeItem(it->second.layout);
                        while(QLayoutItem* item=srow.layout->takeAt(0)){
                            if(QWidget* w=item->widget()){
                                w->deleteLater();
                            }
                            delete item;
                        }
                        srow.layout->deleteLater();
                        inputscore_tracker.erase(it);
                    }
                    enterscorelayout->invalidate();
                    enterscorelayout->activate();

                }else{
                    QMessageBox::critical(this,"Error","Failed to save learners' scores.");
                }
                callback(all_saved); }, Qt::QueuedConnection);
                }
                catch (const std::runtime_error &e)
                    {
                    QString msg = QString::fromStdString(e.what());
                    QMetaObject::invokeMethod(this, [this, callback, msg](){
                if(msg.contains("Connection timed out") || msg.contains("failed to connect"))
                {
                    QMessageBox::critical(this, "Error", msg);
                }else if(msg.contains("No suitable servers found"))                {
                    QMessageBox::critical(this, "Error", "Server is currently unavailable, please try again later");
                }
                else{
                QMessageBox::critical(this,"Error",msg);
                }
                callback(false); }, Qt::QueuedConnection);
                                                 }
                                                 catch (const std::exception &e)
                                                 {
                                                     auto msg = QString::fromStdString(std::string(e.what()));
                                                     QMetaObject::invokeMethod(this, [this, callback, msg]()
                                                                               {
                QMessageBox::critical(this,"Error",msg);
                callback(false); }, Qt::QueuedConnection);
                                                 }
                                                 catch (...)
                                                 {
                                                     QMetaObject::invokeMethod(this, [this, callback]()
                                                                               {
                QMessageBox::critical(this,"Error","An unknown error occurred while saving the scores. Please try again.");
                callback(false); }, Qt::QueuedConnection);
                                                 } });
        QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>> safewatcher(watcher);
        connect(watcher, &QFutureWatcher<void>::finished, this, [this, safewatcher, savedupis]()
                {
        if(!safewatcher)return;
        safewatcher->deleteLater(); });
        watcher->setFuture(future);
}

void SchoolApp::clearlayout(QLayout *layout)
{
        if (!layout)
            return;
        while (QLayoutItem *item = layout->takeAt(0))
        {
            if (QWidget *w = item->widget())
                delete w;
            if (auto childlayout = item->layout())
            {
                clearlayout(childlayout);
            }
            delete item;
        }
}
void SchoolApp::EditingMarks(const LearnersListperGrade &all_learners, const std::string &subject, const std::string &exam,
                             int paper_number, bool full)
{
        if (!isStatusActive())
        {
            QMessageBox::warning(this, "Inactive status", "The subscription status has expired. Make payment to continue using the services");
            stack->setCurrentWidget(homepage);
        }
        clearlayout(enterscorelayout);
        inputscore_tracker.clear();
        std::vector<School::studentforteacher> all_students;
        all_students.reserve(all_learners.students_size());
        for (const auto &st : all_learners.students())
        {
            all_students.push_back(st);
        }
        std::sort(all_students.begin(), all_students.end(), [](const auto &a, const auto &b)
                  { return a.score() > b.score(); });

        auto subname = QString::fromStdString(subject);
        QLabel *examsublabel = new QLabel("Edit " + subname + "'s scores for:" + QString::fromStdString(exam));
        enterscorelayout->addWidget(examsublabel);
        examsublabel->setMaximumHeight(40);

        auto *maxscore = new QLabel("Input the maximum score for this Assessment: ");
        QLineEdit *inputmaxscore = new QLineEdit();
        int maxvalue = 100;
        if (!full)
            inputmaxscore->setText(QString::number(maxvalue));
        inputmaxscore->setValidator(new QIntValidator(1, 500));
        inputmaxscore->setMaximumWidth(50);
        auto *hmaxbox = new QHBoxLayout();
        hmaxbox->addWidget(maxscore);
        hmaxbox->addWidget(inputmaxscore);
        hmaxbox->addStretch();
        enterscorelayout->addLayout(hmaxbox);

        QPushButton *save = new QPushButton("save changes");
        QPushButton *exit = new QPushButton("back");
        auto subj = QString::fromStdString(subject);
        QLabel *subexamlabel = new QLabel(subj + " scores for: " + QString::fromStdString(exam));
        enterscorelayout->addWidget(subexamlabel);
        subexamlabel->setMaximumHeight(40);
        subexamlabel->setStyleSheet("color: #fefefe; font-weight: bold; background-color: #0e0e0e;");

        auto *hlayout = new QHBoxLayout();
        hlayout->addWidget(save);
        hlayout->addWidget(exit);
        auto *header = new QHBoxLayout();
        header->addWidget(new QLabel("UPI NO:"));
        header->addWidget(new QLabel("LEARNER'S NAME"));
        header->addWidget(new QLabel("MARKS"));
        header->addStretch();
        enterscorelayout->addLayout(header);

        for (const auto &st : all_students)
        {
            if (st.score() < 0)
                continue;

            QLabel *upilabel = new QLabel(QString::fromStdString(st.upi()));
            upilabel->setMaximumWidth(110);
            QLabel *namelabel = new QLabel(QString::fromStdString(st.student_name()));
            namelabel->setMaximumWidth(200);

            QLineEdit *score = new QLineEdit();
            score->setMaximumWidth(60);
            score->setText(QString::number(st.score()));
            QDoubleValidator *validate = new QDoubleValidator(0, 100, 1);
            validate->setNotation(QDoubleValidator::StandardNotation);
            score->setValidator(validate);

            connect(score, &QLineEdit::editingFinished, this, [this, score, inputmaxscore]()
                    {
                auto outoftext=inputmaxscore->text().trimmed();
                if(outoftext.isEmpty()){
                    QMessageBox::warning(this,"Empty field","Please input the maximum score value first!");
                    return;
                }
                int outof=outoftext.toInt();
                if(outof<=0){
                    QMessageBox::warning(this,"Invalid value","The maximum score value must be greater than zero!");
                    return;
                }
            bool ok;
            double value=score->text().toDouble(&ok);
            if(ok){
                if(value>outof){
                    QMessageBox::warning(this,"Invalid score","The entered score exceeds the maximum score value!");
                    score->clear();
                    score->setFocus();
                    return;
                }
                score->setText(QString::number(value,'f',1));
            } });

            QHBoxLayout *scorerow = new QHBoxLayout();
            scorerow->addWidget(upilabel);
            scorerow->addWidget(namelabel);
            scorerow->addWidget(score);
            scorerow->addStretch();
            inputscore_tracker.emplace(st.upi(), ScoreRow{scorerow, namelabel, score, upilabel});
            enterscorelayout->addLayout(scorerow);
        }
        enterscorelayout->addLayout(hlayout);
        connect(save, &QPushButton::clicked, this, [this, save, exit, exam, subject, inputmaxscore, paper_number, full]()
                {
        int max=inputmaxscore->text().trimmed().toInt();
        if(max<=0){
            QMessageBox::warning(this,"empty field","Please, enter the maximum score for the paper.");
            return;
        }
        save->setEnabled(false);
        exit->setEnabled(false);
        saving_scores(exam,subject,max,paper_number,full,[=,this](bool finished){
            if(finished){
                save->setEnabled(true);
                exit->setEnabled(true);
            }else{
                save->setEnabled(true);
                exit->setEnabled(true);
            }
        }); });
        connect(exit, &QPushButton::clicked, this, [this]()
                {
       if(!inputscore_tracker.empty()) inputscore_tracker.clear();
        clearlayout(enterscorelayout);
        stack->setCurrentWidget(mygradepage); });
}
void SchoolApp::onExamClicked()
{
        stack->setCurrentWidget(exampage);
}
void SchoolApp::onCreateExamClicked()
{
        if (!isAdmin())
            return;
        stack->setCurrentWidget(createexampage);
}
void SchoolApp::onMyGradesClicked()
{
        stack->setCurrentWidget(mygradepage);
}
void SchoolApp::onManageExamClicked()
{
        if (!isAdmin())
            return;
        stack->setCurrentWidget(manageexampage);
}
void SchoolApp::LoadExams()
{
        try
        {
            std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
            std::string s_id = currentUser.school_id.toStdString();
            ExamList examlist = client.GetExams(s_id, user);
            std::vector<Exam> exams;
            for (const auto &exam : examlist.exams())
            {
                exams.push_back(exam);
            }
            exammodel->clear();
            exammodel->setExams(exams);
        }
        catch (const std::runtime_error &e)
        {
            auto msg = QString::fromStdString(e.what());
            if (msg.contains("failed to connect") || msg.contains("Connection timed out"))
            {
                QMessageBox::critical(this, "Error", "Failed to connect. Please check your internet connection and try again.");
            }
            else if (msg.contains("No suitable servers found"))
            {
                QMessageBox::critical(this, "Error", "Server is currently unavailable, please try again later");
            }
            else
            {
                QMessageBox::critical(this, "Error", QString::fromStdString(e.what()));
            }
        }
        catch (const std::exception &e)
        {
            auto msg = QString::fromStdString(std::string(e.what()));
            QMessageBox::critical(this, "Error", msg);
        }
        catch (...)
        {
            QMessageBox::critical(this, "Error", "Unexpected error occured!");
        }
}
void SchoolApp::HideAnallysisWidgets()
{
        for (const auto &item : studegrademodels)
        {
            if (item.second.first)
            {
                item.second.first->hide();
            }
        }
}
void SchoolApp::GradePerformance(const std::string &grade, const std::string &exam)
{
        bool full = false;
        bool combined = false;
        std::vector<School::exam_weight> combined_ass = {};
        int grade_index = grademodel->getGradeByName(grade);
        const Return_Grade &r_grade = grademodel->getGradeAt(grade_index);

        for (const auto &ex : r_grade.exams())
        {
            if (ex.exam_name() == exam)
            {
                combined = ex.combined_exam();
                full = ex.full_paper();
                if (combined)
                {
                    for (const auto &ass : ex.combinedexams())
                    {
                        School::exam_weight ass_w;
                        ass_w.set_exam_name(ass.exam_name());
                        ass_w.set_weight(ass.weight());
                        combined_ass.push_back(ass_w);
                    }
                }
            }
        }
        bool not_analysed = false;
        if (combined)
        {
            for (auto &it : combined_ass)
            {
                for (const auto &r : r_grade.exams())
                {
                    if (it.exam_name() == r.exam_name())
                    {
                        it.set_full_paper(r.full_paper());
                        not_analysed = r.analysed();
                    }
                }
            }

            if (!not_analysed)
            {
                QMessageBox::warning(this, "Not Analysed", "Both the assessments to combine must be analyzed first!");
                return;
            }
        }
        std::vector<std::pair<int, std::string>> sub_order;

        for (const auto &item : r_grade.subjects())
        {
            sub_order.emplace_back(item.code(), item.subject());
        }
        std::string key = grade + " |" + exam;
        MeritListModel *gradestude = nullptr;
        QWidget *bucket = nullptr;

        auto it = studegrademodels.find(key);
        if (it != studegrademodels.end())
        {
            gradestude = it->second.second;
            bucket = it->second.first;
            bucket->show();
        }
        else
        {
            gradestude = new MeritListModel(this, school_details.category.toStdString());
            gradestude->SetSubjectOrder(sub_order);
            gradestude->setGrade(r_grade);
            bucket = new QWidget();
            bucket->setContentsMargins(0, 0, 0, 0);
            bucket->setStyleSheet(R"(
                QWidget {
                    border: 2px solid #fefefe;
                    border-radius: 12px;
                    background-color: #ffffff;
                    padding: 0px;
                }

                QLabel {
                    color: #e0e0e0;
                    background-color: #333;
                    border-radius: 6px;
                    padding: 4px;
                }

                QPushButton {
                    color: white;
                    background-color: #2D9CDB;
                    border: 1px solid #444;
                    border-radius: 4px;
                    padding: 6px;
                }

                QPushButton:hover {
                    background-color: #3a3a3a;
                }
                )");

            bucket->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            studegrademodels[key] = std::make_pair(bucket, gradestude);

            auto *grid = new QGridLayout(bucket);
            grid->setContentsMargins(1, 1, 1, 1);
            grid->setSpacing(6);
            auto *total_stude = new QLabel(bucket);
            total_stude->setObjectName("totalStudents");
            total_stude->setAlignment(Qt::AlignCenter);

            auto *grademean = new QLabel(bucket);
            grademean->setObjectName("gradeMean");
            grademean->setAlignment(Qt::AlignCenter);

            QPushButton *viewbtn = new QPushButton("View Assessment Analysis.", bucket);
            viewbtn->setFocusPolicy(Qt::NoFocus);

            viewbtn->setEnabled(false);
            grademean->setText("Loading...");
            total_stude->setText("Loading...");

            LoadStudentsScores(grade, exam, gradestude, full, [this, gradestude, viewbtn, grademean, total_stude, exam](bool success)
                               {
            if (!success)
            {
                grademean->setText("Load failed");
                total_stude->setText("");
                return;
            }
            gradestude->setExam(exam);
            QString number ="Total Students: "+ QString::number(gradestude->rowCount());
            total_stude->setText(number);

            grademean->setText("Grade mean: "+ QString::number(gradestude->gradeMean()));
            viewbtn->setEnabled(true); }, combined_ass);

            auto *gradelabel = new QLabel(QString::fromStdString(grade + " " + exam + " assessment."), bucket);
            gradelabel->setStyleSheet("color:#4fc3f7; font-weight:bold;");

            grid->addWidget(gradelabel, 0, 0, 1, 3);
            grid->addWidget(total_stude, 1, 0);
            grid->addWidget(grademean, 1, 2);
            grid->addWidget(viewbtn, 2, 0, 1, 3);
            grid->setAlignment(Qt::AlignCenter);

            vboxhome->addWidget(bucket, 0, Qt::AlignTop);
            vboxhome->addStretch();

            connect(viewbtn, &QPushButton::clicked, this, [this, gradestude, bucket]()
                    {
            merittable->setModel(gradestude);
            stack->setCurrentWidget(meritpage); });
        }
}

void SchoolApp::LoadStudentsScores(const std::string &grade, const std::string &exam, MeritListModel *model, bool p,
                                   const std::function<void(bool)> &finished, std::vector<School::exam_weight> exams)
{
        [[maybe_unused]] QFuture<void> future = QtConcurrent::run([this, grade, exam, exams, model, p, finished]()
                                                                  {
        try
        {
            std::string user ="Name: "+ currentUser.teachername.toStdString()
                + " code:"+ std::to_string(currentUser.teachercode);

            std::string s_id =currentUser.school_id.toStdString();
            School::MeritList studentlist;
           if(!exams.empty()){
                School::CombinedMeritRequest request;
                request.set_school_id(s_id);
                request.set_grade(grade);
                request.set_exam_name(exam);
                for(const auto& item:exams){
                    auto* Assess=request.add_exams_to_combine();
                    Assess->set_exam_name(item.exam_name());
                    Assess->set_weight(item.weight());
                    Assess->set_full_paper(item.full_paper());
                }
                studentlist=client.FetchCombinedExamMerit(request,user);
           }else{
                studentlist=client.FetchStudentsScores(grade,exam,s_id,user,p);
            }

            std::vector<Studentmerit> grd_stude;

            grd_stude.reserve(studentlist.learners().size());

            for (const auto &l:studentlist.learners())
            {
                Studentmerit st;
                st.name =l.student_name();

                st.sex =School::Sex_Name(l.sex());
                st.upi =l.upi();

                for (const auto &subs : l.scores())
                {
                    Subject l_sub;

                    l_sub.subject =subs.subject();

                    l_sub.marks =subs.score();

                    l_sub.level =subs.level();

                    st.subjects.emplace_back(l_sub);
                }
                if(l.combinedscores_size()>0){
                    for(const auto&c_subs:l.combinedscores()){
                        Subject c_subject;
                        c_subject.subject=c_subs.subject_name();
                        c_subject.marks=c_subs.score();
                        c_subject.exam_name=c_subs.exam_name();
                        st.combined_subjects.emplace_back(c_subject);
                    }
                }
                grd_stude.push_back(st);
            }
            QMetaObject::invokeMethod(this,[model,grd_stude = std::move(grd_stude),finished]()
            {
                model->clear();
                model->setStudents(grd_stude);
                finished(true);
            },
            Qt::QueuedConnection);
        }
        catch (const std::runtime_error &e)
        {
            QString error =QString::fromStdString(e.what());

            QMetaObject::invokeMethod(this,[this, error, finished]()
            {
                if(error.contains("Connection timed out")||error.contains("failed to connect")){
                    QMessageBox::critical(this,"Loading Error","Failed to connect. Please check your internet connection and try again.");
                }else if(error.contains("No suitable servers found")){
                    QMessageBox::critical(this,"Loading Error","Server is currently unavailable, please try again later");
                }
                else {
                QMessageBox::critical(this,"Loading Error",error);
                }
                finished(false);
            },
            Qt::QueuedConnection);
        } });
}

void SchoolApp::Analysis()
{
        QPlainTextEdit *editor = new QPlainTextEdit();
        editor->setPlainText("There are no existing analysed Assessments!");
        vboxhome->addWidget(editor);
        editor->setReadOnly(true);
        editor->setMaximumHeight(50);
        editor->setVisible(false);

        if (exammodel->rowCount() == 0)
            LoadExams();
        if (exammodel->rowCount() == 0)
            return;
        if (grademodel->rowCount() == 0)
            LoadGrades();
        if (grademodel->rowCount() == 0)
            return;

        connect(juniorbtn, &QPushButton::clicked, this, [this, editor]()
                {
                HideAnallysisWidgets();
                editor->setVisible(false);
                bool found = false;

                for (int i = 0; i < grademodel->rowCount(); ++i)
                {
                    const Return_Grade &grd = grademodel->getGradeAt(i);

                    if (grd.level() != School::Category::JUNIOR)
                    {
                        continue;
                    }
                    // find latest analysed exam
                    std::optional<std::string> latestExam;

                    for (const auto &ass :
                         grd.exams())
                    {
                        if (!ass.analysed())
                            continue;
                        latestExam = ass.exam_name();
                    }

                    if (!latestExam.has_value())
                        continue;
                    found = true;
                    GradePerformance(grd.name(), latestExam.value());
                }

                if (!found)
                {
                    editor->setVisible(true);
                } });

        connect(primarybtn, &QPushButton::clicked, this, [this, editor]()
                {
         bool found=false;
         HideAnallysisWidgets();
         editor->setVisible(false);
         bool found_ass=false;
         for(int i=0;i<grademodel->rowCount();++i){
            const Return_Grade& pgrd=grademodel->getGradeAt(i);
            if (pgrd.level() == School::Category::JUNIOR)
                    {
                        continue;
                    }
            std::optional<std::string> latest;

            for(const auto& exms:pgrd.exams()){
                if(!exms.analysed())continue;
                latest=exms.exam_name();
            }
            if(!latest.has_value())continue;
            found=true;
            GradePerformance(pgrd.name(),latest.value());

         }
        if(!found){
            editor->setVisible(true);
        } });
}
void SchoolApp::setloadedSubject(const std::string &grade, const std::string &exam, const std::string &subject, bool full_p, int ppno)
{
        QFuture<void> future = QtConcurrent::run([=, this]()
                                                 {
       try{
        std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
        std::string s_id=currentUser.school_id.toStdString();
         std::string reply=client.setLoadedSubjects(grade,exam,subject,s_id,user,full_p,ppno);
       }
       catch(const std::runtime_error& e){
        QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
        if(e.contains("failed to connect")||e.contains("Connection timed out")){
            QMessageBox::critical(this,"Loading error","Failed to connect. Please check your internet connection and try again.");
        }else if(e.contains("No suitable servers found")){
            QMessageBox::critical(this,"Loading error","Server is currently unavailable, please try again later");
        }
        else {
            QMessageBox::critical(this,"Loading error",e);
            }
        },Qt::QueuedConnection);
        
        }
        catch(const std::exception& e){
            QMetaObject::invokeMethod(this,[this,e](){
                QMessageBox::critical(this,"Internal Error","Internal "+QString::fromStdString(std::string(e.what())));
            },Qt::QueuedConnection);
            
        }
        catch(...){
            QMetaObject::invokeMethod(this,[this](){
                QMessageBox::critical(this,"Error","Unexpected error occured!");
            }); 
        } });
        QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>> safewatcher(watcher);
        connect(watcher, &QFutureWatcher<void>::finished, this, [this, safewatcher]()
                {
        if(!safewatcher)return;
        
        safewatcher->deleteLater(); });
        watcher->setFuture(future);
}

bool SchoolApp::isallsubjectsLoaded(const std::string &grade, const std::string &exam)
{
        try
        {
            bool loaded = false;
            std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
            std::string s_id = currentUser.school_id.toStdString();
            SubjectList sublist = client.fetchLoadedSubjects(grade, exam, s_id, user);
            if (grademodel->rowCount() == 0)
                LoadGrades();
            int row = grademodel->getGradeByName(grade);
            const Return_Grade &grd = grademodel->getGradeAt(row);
            bool full = false;
            for (const auto &paper : grd.exams())
            {
                if (paper.exam_name() == exam)
                {
                    full = paper.full_paper();
                    break;
                }
            }
            if (full)
            {
                if (sublist.subject().empty())
                    return true;
                QStringList notloaded;
                for (const auto &sub : sublist.subject())
                {
                    notloaded.append(QString::fromStdString(sub));
                }
                QString unloadedtext = notloaded.join(", ");
                QMessageBox::information(this, "not loaded", "Scores for " + unloadedtext + " have not been loaded!");
                return false;
            }
            else
            {

                std::set<std::string> l_areas;
                for (const auto &sub : sublist.subject())
                {
                    l_areas.insert(sub);
                }
                QStringList missing;
                for (const auto &sub : grd.subjects())
                {
                    if (l_areas.contains(sub.subject()))
                        continue;
                    missing.append(QString::fromStdString(sub.subject()));
                }
                if (missing.isEmpty())
                {
                    loaded = true;
                }
                if (!loaded)
                {
                    QString text = missing.join(", ");
                    QMessageBox::information(this, "not loaded", "Scores for " + text + " have not been loaded!");
                }
                return loaded;
            }
        }
        catch (const std::runtime_error &e)
        {
            auto msg = QString::fromStdString(e.what());
            if (msg.contains("failed to connect") || msg.contains("Connection timed out"))
            {
                QMessageBox::critical(this, "Error", "Failed to connect. Please check your internet connection and try again.");
            }
            else if (msg.contains("No suitable servers found"))
            {
                QMessageBox::critical(this, "Error", "Server is currently unavailable, please try again later");
            }
            else
            {
                QMessageBox::critical(this, "Error", QString::fromStdString(e.what()));
            }
            return false;
        }
}
QString SchoolApp::GetGrade(const double &pts)
{
        int point = static_cast<int>(std::round(pts));
        if (school_details.category == "SECONDARY")
        {
            if (point >= 12)
                return "A";
            else if (point >= 11)
                return "A-";
            else if (point >= 10)
                return "B+";
            else if (point >= 9)
                return "B";
            else if (point >= 8)
                return "B-";
            else if (point >= 7)
                return "C+";
            else if (point >= 6)
                return "C";
            else if (point >= 5)
                return "C-";
            else if (point >= 4)
                return "D+";
            else if (point >= 3)
                return "D";
            else if (point >= 2)
                return "D-";
            else if (point >= 0)
                return "E";
            else
            {
                return "";
            }
        }
        else
        {
            if (point >= 8)
                return "EE1";
            else if (point >= 7)
                return "EE2";
            else if (point >= 6)
                return "ME1";
            else if (point >= 5)
                return "ME2";
            else if (point >= 4)
                return "AE1";
            else if (point >= 3)
                return "AE2";
            else if (point >= 2)
                return "BE1";
            else if (point >= 0)
                return "BE2";
            else
            {
                return "";
            }
        }
}
void SchoolApp::meritStatistics(ExportMerit &sta)
{
        const int rows = sta.model->rowCount();
        const int cols = sta.model->columnCount();

        for (int i = 0; i < rows; ++i)
        {
            auto student = sta.model->getStudentAt(i);
            QString name = QString::fromStdString(student.name);
            QString adm = QString::fromStdString(student.upi);

            for (const auto &sub : student.subjects)
            {
                SubjectStudent item;
                item.name = name;
                item.adm = adm;
                item.marks = sub.marks;
                item.gender = QString::fromStdString(student.sex);
                item.level = QString::fromStdString(sub.level);

                sta.bestscorers[QString::fromStdString(sub.subject)].push_back(item);
            }
        }
        // sort student per subject from  best
        for (auto it = sta.bestscorers.begin(); it != sta.bestscorers.end(); ++it)
        {
            auto &vec = it.value();
            std::sort(vec.begin(), vec.end(), [](const SubjectStudent &a, const SubjectStudent &b)
                      { return a.marks > b.marks; });
        }
        int col_level=-1;
        int col_pts=-1;
        for (int r = 0; r < rows; ++r)
        {
            for (int c = 0; c < cols; ++c)
            {
                auto idx = sta.model->index(r, c);
                QVariant value = sta.model->data(idx, Qt::DisplayRole);
                QString lev=sta.model->headerData(c,Qt::Horizontal,Qt::DisplayRole).toString().trimmed();
                if(lev=="LVL"){
                    col_level = c;
                }
                else if(lev=="PTS"){
                    col_pts = c;
                }
                if (c == col_level)
                {
                    sta.gradesCount[value.toString().trimmed()]++;
                }
                if (c == col_pts)
                {
                    sta.totalPoints += value.toInt();
                }
                if (c >= 3 && c <= cols - 5)
                {
                    QString subject = sta.model->headerData(c, Qt::Horizontal, Qt::DisplayRole).toString().trimmed();
                    QString level = sta.model->data(idx, Qt::UserRole).toString();

                    QString str = value.toString().trimmed();
                    QRegularExpression re(R"(^\s*(\d+(\.\d+)?))");
                    QRegularExpressionMatch match = re.match(str);

                    bool ok = false;
                    double marks = -1;

                    if (match.hasMatch())
                    {
                        marks = match.captured(1).toDouble(&ok);
                    }
                    if (marks >= 0)
                    {
                        sta.subjectMarks[subject] += marks;
                        sta.subjectCount[subject]++;
                    }
                    if (!level.isEmpty())
                    {
                        sta.subjectGradeCount[subject][level]++;
                    }
                }
            }
        }
        if (school_details.category == "SECONDARY")
        {
            sta.gradesOrder = {"A", "A-", "B+", "B", "B-", "C+", "C", "C-", "D+", "D", "D-", "E", "X"};
        }
        else
        {
            sta.gradesOrder = {"EE1", "EE2", "ME1", "ME2", "AE1", "AE2", "BE1", "BE2", "X"};
        }
}
void SchoolApp::MeritList(QXlsx::Document &xlsx, const ExportMerit &data)
{
        xlsx.addSheet("Meritlist");
        xlsx.selectSheet("Meritlist");
        const int cols = data.model->columnCount();
        const int rows = data.model->rowCount();

        QXlsx::Format titleFormat;
        titleFormat.setFontBold(true);
        titleFormat.setFontSize(14);
        titleFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        xlsx.mergeCells(QXlsx::CellRange(1, 1, 1, cols));
        xlsx.write(1, 1, school_details.name, titleFormat);

        xlsx.mergeCells(QXlsx::CellRange(2, 1, 2, cols));
        xlsx.write(2, 1, data.examTitle, titleFormat);

        QXlsx::Format headerFormat;
        headerFormat.setFontBold(true);
        headerFormat.setFontSize(13);
        headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        headerFormat.setBorderStyle(QXlsx::Format::BorderThin);

        QXlsx::Format textFormat;
        textFormat.setFontSize(12);
        textFormat.setHorizontalAlignment(QXlsx::Format::AlignLeft);
        textFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
        textFormat.setBorderStyle(QXlsx::Format::BorderThin);

        QXlsx::Format dataFormat;
        dataFormat.setBorderStyle(QXlsx::Format::BorderThin);
        dataFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        dataFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
        dataFormat.setBorderStyle(QXlsx::Format::BorderThin);

        for (int i = 0; i < cols; ++i)
        {
            xlsx.write(3, i + 1, data.model->headerData(i, Qt::Horizontal, Qt::DisplayRole), headerFormat);
        }
        for (int r = 0; r < rows; ++r)
        {
            for (int c = 0; c < cols; ++c)
            {
                QModelIndex idx = data.model->index(r, c);
                QVariant value = data.model->data(idx, Qt::DisplayRole);

                QXlsx::Format fmt = (c <= 1) ? textFormat : dataFormat;
                xlsx.write(r + 4, c + 1, value, fmt);
            }
        }
}
void SchoolApp::exporttoExcel(MeritListModel *model, const QString &filename)
{
        if (!model || model->rowCount() == 0)
            return;
        auto currentfilename = filename;
        QString safefile = currentfilename.remove(QRegularExpression(R"([<>:"/\\|?*])"));
        QString name = safefile + ".xlsx";
        QString meritsavepath = resolveSavePath(name);
        const School::Return_Grade &grd = model->getCurrentGrade();

        auto fi = filename;
        QString examtitle = fi.remove(QRegularExpression("[|()]"));

        examtitle = examtitle.simplified();
        examtitle += " ASSESSMENT LIST";

        QXlsx::Document xlsx;
        ExportMerit statics;
        statics.model = model;
        statics.examTitle = examtitle;
        statics.grade = grd;
        meritStatistics(statics);

        MeritList(xlsx, statics);
        AnalysisBreakdown(xlsx, statics);

        QFileInfo info(meritsavepath);
        bool success = xlsx.saveAs(meritsavepath);
        if (success)
        {
            QMessageBox::information(this, "Export Complete",
                                     "Excel file has been exported successfully.\n\nLocation:\n" + meritsavepath);
        }
        else
        {
            QMessageBox::critical(this, "Export Failed", "Failed to export Excel file.");
        }
}
void SchoolApp::AnalysisBreakdown(QXlsx::Document &xlsx, const ExportMerit &data)
{
        xlsx.addSheet("Breakdown");
        xlsx.selectSheet("Breakdown");

        const int cols = data.model->columnCount();

        QXlsx::Format dataFormat;
        dataFormat.setBorderStyle(QXlsx::Format::BorderThin);
        dataFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        dataFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
        dataFormat.setBorderStyle(QXlsx::Format::BorderThin);

        QXlsx::Format headerFormat;
        headerFormat.setFontBold(true);
        headerFormat.setFontSize(13);
        headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
        headerFormat.setBorderStyle(QXlsx::Format::BorderThin);

        QXlsx::Format textFormat;
        textFormat.setBorderStyle(QXlsx::Format::BorderThin);
        textFormat.setHorizontalAlignment(QXlsx::Format::AlignLeft);
        textFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
        textFormat.setBorderStyle(QXlsx::Format::BorderThin);

        QVector<SubjectBreakdown> breakdowns;
        for (const auto &subject : data.subjectGradeCount.keys())
        {
            double pts = 0.0;
            int entries = 0;
            for (const auto &g : data.gradesOrder)
            {
                int count = data.subjectGradeCount[subject].value(g, 0);
                entries += count;
                pts += GetGradePoint(g, count);
            }
            double marks = data.subjectMarks.value(subject, 0.0);
            int studecount = data.subjectCount.value(subject, 0);

            SubjectBreakdown b;
            b.subj = subject;
            b.entries = entries;
            b.av_pts = (pts > 0) ? pts / entries : 0;
            b.av_marks = (studecount > 0) ? marks / studecount : 0;
            breakdowns.push_back(b);
        }
        std::sort(breakdowns.begin(), breakdowns.end(), [](const auto &a, const auto &b)
                  {
        if(a.av_pts!=b.av_pts)return a.av_pts>b.av_pts;
        return a.av_marks>b.av_marks; });

        xlsx.mergeCells(QXlsx::CellRange(1, 1, 1, cols));
        xlsx.write(1, 1, QString::fromStdString(data.grade.name()) + " Performance Level Breakdown", headerFormat);

        int col = 2;
        int startrow = 2;
        xlsx.write(startrow, 1, "Grade", headerFormat);
        for (const auto &item : data.gradesOrder)
        {
            xlsx.write(startrow, col, item, headerFormat);
            col++;
        }
        xlsx.write(startrow, col, "ENTRY", headerFormat);
        xlsx.write(startrow, col + 1, "A.MRK", headerFormat);
        xlsx.write(startrow, col + 2, "A.PTs", headerFormat);
        xlsx.write(startrow, col + 3, "LVL", headerFormat);

        int totalEntry = 0;
        col = 2;
        xlsx.write(startrow + 1, 1, QString::fromStdString(data.grade.name()), headerFormat);
        for (const auto &item : data.gradesOrder)
        {
            int count = data.gradesCount.value(item, 0);
            totalEntry += count;
            xlsx.write(startrow + 1, col, count, dataFormat);
            ++col;
        }
        double avg_marks = 0.0;
        double avg_pts = 0.0;
        int allsubcount = 0;
        for (const auto &item : breakdowns)
        {
            if (item.av_marks > 0)
            {
                avg_marks += item.av_marks;
                allsubcount++;
            }

            avg_pts += item.av_pts;
        }
        avg_pts = (allsubcount == 0) ? 0 : avg_pts / allsubcount;
        avg_marks = (allsubcount == 0) ? 0 : avg_marks / allsubcount;

        xlsx.write(startrow + 1, col, totalEntry, headerFormat);
        xlsx.write(startrow + 1, col + 1, QString::number(avg_marks, 'f', 3), headerFormat);
        xlsx.write(startrow + 1, col + 2, QString::number(avg_pts, 'f', 3), headerFormat);
        xlsx.write(startrow + 1, col + 3, GetGrade(avg_pts), headerFormat);

        int subjectRow = startrow + 3;
        col = 1;
        xlsx.mergeCells(QXlsx::CellRange(subjectRow, col, subjectRow, cols));
        xlsx.write(subjectRow, col, "Subject's Performance Breakdown", headerFormat);

        int gcol = 2;
        subjectRow += 1;
        xlsx.write(subjectRow, 1, "Subject", headerFormat);
        for (const auto &item : data.gradesOrder)
        {
            xlsx.write(subjectRow, gcol++, item, headerFormat);
        }
        xlsx.write(subjectRow, gcol++, "ENTRY", headerFormat);
        xlsx.write(subjectRow, gcol++, "A.MRK", headerFormat);
        xlsx.write(subjectRow, gcol++, "A.PTs", headerFormat);
        xlsx.write(subjectRow, gcol++, "LVL", headerFormat);

        subjectRow += 1;
        for (const auto &item : breakdowns)
        {
            int subcol = 1;
            int total = 0;
            xlsx.write(subjectRow, subcol++, item.subj, textFormat);
            for (const auto &level : data.gradesOrder)
            {
                int count = data.subjectGradeCount[item.subj].value(level, 0);
                total += count;
                xlsx.write(subjectRow, subcol++, count, dataFormat);
            }

            xlsx.write(subjectRow, subcol++, total, headerFormat);
            xlsx.write(subjectRow, subcol++, QString::number(item.av_marks, 'f', 3), headerFormat);
            xlsx.write(subjectRow, subcol++, QString::number(item.av_pts, 'f', 3), headerFormat);
            xlsx.write(subjectRow, subcol, GetGrade(item.av_pts), headerFormat);
            subjectRow++;
        }

        // best three learners per subject handling ties also
        // Create A new sheet
        xlsx.addSheet("Subjects top");
        xlsx.selectSheet("Subjects top");

        int studentRow = 2;
        int MaxNameLength = 1;
        for (auto it = data.bestscorers.begin(); it != data.bestscorers.end(); ++it)
        {
            const auto &subject = it.key();
            const auto &learners = it.value();
            // Header for subject
            studentRow += 2;
            xlsx.mergeCells(QXlsx::CellRange(studentRow, 1, studentRow, 7));
            xlsx.write(studentRow, 1, subject + " Highest Scorers", headerFormat);

            int rank = 1;
            studentRow += 1;
            xlsx.write(studentRow, 2, "ADM", headerFormat);
            xlsx.write(studentRow, 3, "GND", headerFormat);
            xlsx.write(studentRow, 4, "NAME", headerFormat);
            xlsx.write(studentRow, 5, "MRKS", headerFormat);
            xlsx.write(studentRow, 6, "LVL", headerFormat);
            xlsx.write(studentRow, 7, "RANK", headerFormat);
            studentRow += 1;
            for (int i = 0; i < learners.size(); ++i)
            {
                auto item = learners[i];
                MaxNameLength = std::max(MaxNameLength, static_cast<int>(item.name.length()));

                if (i >= 3 && item.marks < learners[i - 1].marks)
                    break;

                if (i > 0 && item.marks != learners[i - 1].marks)
                {
                    rank++;
                }
                xlsx.write(studentRow, 2, item.adm, dataFormat);
                xlsx.write(studentRow, 3, (item.gender == "Male") ? "M" : "F", dataFormat);
                xlsx.write(studentRow, 4, item.name, textFormat);
                xlsx.write(studentRow, 5, item.marks, dataFormat);
                xlsx.write(studentRow, 6, item.level, dataFormat);
                xlsx.write(studentRow, 7, rank, dataFormat);
                studentRow++;
            }
            xlsx.setColumnWidth(4, MaxNameLength + 5);
        }
}
int SchoolApp::GetGradePoint(const QString &grade, const double &count)
{
        if (grade == "A")
            return count * 12;
        else if (grade == "A-")
            return count * 11;
        else if (grade == "B+")
            return count * 10;
        else if (grade == "B")
            return count * 9;
        else if (grade == "B-")
            return count * 8;
        else if (grade == "C+")
            return count * 7;
        else if (grade == "C")
            return count * 6;
        else if (grade == "C-")
            return count * 5;
        else if (grade == "D+")
            return count * 4;
        else if (grade == "D")
            return count * 3;
        else if (grade == "D-")
            return count * 2;
        else if (grade == "E")
            return count * 1;
        else if (grade == "EE1")
            return count * 8;
        else if (grade == "EE2")
            return count * 7;
        else if (grade == "ME1")
            return count * 6;
        else if (grade == "ME2")
            return count * 5;
        else if (grade == "AE1")
            return count * 4;
        else if (grade == "AE2")
            return count * 3;
        else if (grade == "BE1")
            return count * 2;
        else if (grade == "BE2")
            return count * 1;
        else
            return 0;
}
QString SchoolApp::resolveSavePath(const QString &filename)
{
#ifdef Q_OS_ANDROID
        return QFileDialog::getSaveFileName(nullptr, "Save Merit List", filename, "Excel Files(*.xlsx)");
#else
        QString downloadDir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
        return QDir(downloadDir).filePath(filename);

#endif
}
void SchoolApp::SetupMeritPage()
{
        meritpage = new QWidget();
        QVBoxLayout *vmeritlayout = new QVBoxLayout(meritpage);
        vmeritlayout->setContentsMargins(0, 0, 0, 0);

        merittable = new QTableView(meritpage);
        merittable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        merittable->setSelectionBehavior(QAbstractItemView::SelectRows);
        merittable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        merittable->setAlternatingRowColors(true);

        QPushButton *exportbtn = new QPushButton("Download As Excel.");
        QPushButton *backbtn = new QPushButton("back");
        auto *hboxlayout = new QHBoxLayout();
        hboxlayout->addWidget(backbtn);
        hboxlayout->addWidget(exportbtn);

        vmeritlayout->addWidget(merittable);
        vmeritlayout->addLayout(hboxlayout);
        connect(backbtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(homepage); });
        connect(exportbtn, &QPushButton::clicked, this, [this]()
                {
        MeritListModel* model=static_cast<MeritListModel*>(merittable->model());
        if(!model||model->rowCount()==0){
            QMessageBox::warning(this,"No data","No data available to export.");
            return;
        }
        QString excel_name=QString::fromStdString(model->getCurrentGrade().name()+"|"+model->getExamName());
        exporttoExcel(model,excel_name); });
        meritpage->setStyleSheet(R"(
        QWidget {
            background-color: #f0f2f5;
            color: #0a0a0a;
        }
        QTableView {
            background-color: white;
            border: 1px solid #ccc;
            border-radius: 8px;
            gridline-color: #e0e0e0;
        }
        QTableView::item{
            padding: 8px;
            color: #0f0f0f;
        }
        QHeaderView::section {
            background-color: #2980b9;
            color: white;
            padding: 6px;
            border: none;
            font-weight: bold;

        }
        QTableView::item::selected {
            color: #2c3e50;
            background-color: #d6eaf8;
        }
        QPushButton {
            background-color: #2980b9;
            color: white;
            padding: 8px 16px;
            border: none;
            border-radius: 4px;
        }
        QPushButton:hover {
            background-color: #3498db;
        }
    )");
}
void SchoolApp::SetupLoginPage()
{
        loginPage = new QWidget();
        loginPage->setStyleSheet(R"(
        QWidget {
            background-color: #b6babb;
        }
        QLabel {
            font-size: 14px;
            color: #43688d;
        }
        QLineEdit {
            padding: 8px;
            border: 2px solid #0b0d0e;
            border-radius: 4px;
        }
        QPushButton {
            background-color: #2980b9;
            color: white;
            padding: 8px 16px;
            border: none;
            border-radius: 4px;
        }
        QPushButton:hover {
            background-color: #3498db;
        }
    )");

        QVBoxLayout *vloginlayout = new QVBoxLayout(loginPage);
        vloginlayout->setContentsMargins(50, 80, 50, 50);
        vloginlayout->setSpacing(16);

        auto *title = new QLabel("NYOL Exam Manager", loginPage);
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet("font-size: 24px; font-weight: bold; color: #2c3e50;");

        QLabel *usernameLabel = new QLabel("Enter UserName:");
        loginUserNameEdit = new QLineEdit();
        loginUserNameEdit->setPlaceholderText("username@nyol");
        loginUserNameEdit->setMaximumWidth(300);

        loginPasswordEdit = new QLineEdit();
        loginPasswordEdit->setPlaceholderText("Password");
        loginPasswordEdit->setEchoMode(QLineEdit::Password);
        loginPasswordEdit->setMaximumWidth(300);

        loginButton = new QPushButton("Login");
        loginButton->setMaximumWidth(100);

        loginStatusLabel = new QLabel();
        loginStatusLabel->setWordWrap(true);
        loginStatusLabel->setAlignment(Qt::AlignCenter);
        loginStatusLabel->setStyleSheet("color: #e74c3c; min-height: 40px;");

        auto *resetbtn = new QPushButton("forgot password?");

        vloginlayout->addStretch(1);
        vloginlayout->addWidget(title);
        vloginlayout->addSpacing(30);
        vloginlayout->addWidget(usernameLabel, 0, Qt::AlignHCenter);
        vloginlayout->addWidget(loginUserNameEdit, 0, Qt::AlignHCenter);
        vloginlayout->addSpacing(12);
        vloginlayout->addWidget(new QLabel("Password:"), 0, Qt::AlignHCenter);
        vloginlayout->addWidget(loginPasswordEdit, 0, Qt::AlignHCenter);
        vloginlayout->addSpacing(20);
        vloginlayout->addWidget(loginButton, 0, Qt::AlignHCenter);
        vloginlayout->addWidget(resetbtn, 0, Qt::AlignHCenter);
        vloginlayout->addWidget(loginStatusLabel, 0, Qt::AlignHCenter);
        vloginlayout->addStretch(2);

        SetupResetPasswordPage();
        stack->addWidget(resetpasswordpage);

        connect(loginButton, &QPushButton::clicked, this, &SchoolApp::tryLogin);
        connect(loginPasswordEdit, &QLineEdit::returnPressed, this, &SchoolApp::tryLogin);
        connect(loginUserNameEdit, &QLineEdit::returnPressed, this, &SchoolApp::tryLogin);
        connect(resetbtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(resetpasswordpage); });
}
void SchoolApp::tryLogin()
{
        loginStatusLabel->clear();
        loginButton->setEnabled(false);
        loginStatusLabel->setText("Connecting...");

        std::string username = loginUserNameEdit->text().trimmed().toStdString();
        std::string password = loginPasswordEdit->text().toStdString();
        if (username.empty() || password.empty())
        {
            loginStatusLabel->setText("Please Enter Username and Password!");
            loginButton->setEnabled(true);
            return;
        }
        size_t pos = username.find('@');
        std::string s_id = username.substr(pos + 1);

        QFuture<void> future = QtConcurrent::run([this, username, s_id, password]()
                                                 {
        try{            
            School::Teacher teacher=client.TeacherLogin(username,password);
            School::school details=FetchSchoolDetails(s_id);
            
            QMetaObject::invokeMethod(this,[this,username,teacher,details](){
                
                school_details.name=QString::fromStdString(details.name());
                school_details.email=QString::fromStdString(details.email());
                school_details.address=QString::fromStdString(details.address());
                school_details.motto=QString::fromStdString(details.school_motto());
                school_details.category=QString::fromStdString(School::Category_Name(details.category()));
                school_details.School_id=QString::fromStdString(details.school_id());
                school_details.school_head=QString::fromStdString(details.school_head());
               
                currentUser.loggedin=true;            
                currentUser.role=QString::fromStdString(Role_Name(teacher.role()));
                currentUser.teachername=QString::fromStdString(teacher.name());
                currentUser.teachercode=teacher.code();
                currentUser.school_id=QString::fromStdString(teacher.school_id());

                GetLatestInvoice_Receipt();
                 if(latest_invoice.status=="INVOICE_PAID"||latest_invoice.timediff>0){
                    school_details.subscription_status="ACTIVE";
                }else if(latest_invoice.status!="INVOICE_PAID"&&latest_invoice.timediff<0){
                    school_details.subscription_status="EXPIRED";
                }

                buildMainUi();
                adaptiveScreenSize();
                if(isAdmin()){
                    if(latest_invoice.status=="INVOICE_PENDING"&&latest_invoice.timediff>0){
                        QMessageBox::information(this,
                            "Payment Reminder","Your subscription expires on "+latest_invoice.dueDate+".\nDownload the invoice from school Info page and make payment to avoid service interruption.");
                    }else if(latest_invoice.status=="INVOICE_PENDING"&&latest_invoice.timediff<0){
                        QMessageBox::critical(this,
                            "Subscription Expired","Your subscription expired on "+latest_invoice.dueDate+".\nPlease download the invoice from school Info page and make payment to continue using the service.");
                            stack->setCurrentWidget(schoolpage);
                    }
                }

                loginStatusLabel->clear();
                loginButton->setEnabled(true);
                loginUserNameEdit->clear();
                loginPasswordEdit->clear();
            },Qt::QueuedConnection);
        }
        catch(const std::runtime_error& e){
            QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(e.what())](){
                if(msg.contains("Network is unreachable")||msg.contains("no route to host")||msg.contains("timed out")){
                    loginStatusLabel->setText("Login failed: Network error. Please check your internet connection.");
                    loginButton->setEnabled(true);
                    return;
                }else if(msg.contains("Connection refused")||msg.contains("handshaker")||msg.contains("failed to connect to all")){
                loginStatusLabel->setText("Failed to connect to server. Service is temporarily unavailable, try again later.");
                 loginButton->setEnabled(true);
                }
                else if(msg.contains("No suitable servers found")){
                    loginStatusLabel->setText("Failed to connect to server. Service is temporarily unavailable, try again later.");
                 loginButton->setEnabled(true);
                }
                else{
                    loginStatusLabel->setText("Failed: " + msg);
                loginButton->setEnabled(true);
                }
            },Qt::QueuedConnection);
        }
        catch(const std::exception& e){
            QMetaObject::invokeMethod(this,[this,msg=QString::fromStdString(e.what())](){
                loginStatusLabel->setText("Login failed: Error code " + msg);
                loginButton->setEnabled(true);
            },Qt::QueuedConnection);
        }
        catch(...){
            QMetaObject::invokeMethod(this,[this](){
                loginStatusLabel->setText("Login Failed, Unexpected error occured!");
                loginButton->setEnabled(true);
            },Qt::QueuedConnection);
        } });
        QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>> safewatcher(watcher);
        connect(watcher, &QFutureWatcher<void>::finished, this, [this, safewatcher]()
                {
        if(!safewatcher)return;
        safewatcher->deleteLater(); });
        watcher->setFuture(future);
}
void SchoolApp::buildMainUi()
{
        if (isMainUiBuilt)
            return;
        isMainUiBuilt = true;

        teachermodel = new TeacherModel(this);
        grademodel = new GradeModel(this);
        exammodel = new ExamListModel(this);
        studentlist = new StudentModel(this);
        schoolmodel = new SchoolModel(this);
        subjectmodel = new SubjectModel(this, school_details.category.toStdString());

        central = new QWidget();
        QVBoxLayout *mainlayout = new QVBoxLayout(central);
        mainlayout->setContentsMargins(0, 0, 0, 0);
        mainlayout->setSpacing(0);
        // Top bar
        topBar = new QWidget(central);
        topBar->setMaximumHeight(50);
        topBar->setStyleSheet("background: #2c3e50; color: white; padding: 8px;");
        auto *toplayout = new QHBoxLayout(topBar);
        toplayout->addWidget(new QLabel(QString("Logged in: " + currentUser.teachername)));
        mainlayout->addWidget(topBar);
        QPushButton *schoolinfoBtn = new QPushButton("School Info");
        schoolinfoBtn->setStyleSheet("background-color: #2980b9; color: white; padding: 6px 12px; border: none; border-radius: 6px;");
        toplayout->addStretch();
        toplayout->addWidget(schoolinfoBtn);

        connect(schoolinfoBtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(schoolpage); });

        MainScroll = new QScrollArea(central);
        MainScroll->setWidgetResizable(true);
        stack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        MainScroll->setWidget(stack);
        mainlayout->addWidget(MainScroll, 1);
        QScroller::grabGesture(MainScroll->viewport(), QScroller::TouchGesture);

        // BottomBar
        bottomBar = new QWidget(central);
        bottomBar->setStyleSheet(R"(
        QPushButton {
            background-color: #1e88e5;
            color: white;
            border: none;
            padding: 6px 12px;
            border-radius: 6px;
        }
        QWidget{
            background-color: #2c3e50;
            color: white;
            padding: 4px;
        }
        QPushButton:hover {
            background-color: #23c015;
        }
    )");

        bottomBar->setMaximumHeight(45);
        mainlayout->addWidget(bottomBar);

        auto *hbottomlayout = new QHBoxLayout(bottomBar);
        QPushButton *homeBtn = new QPushButton("Home");
        QPushButton *logoutbtn = new QPushButton("Logout");
        QPushButton *developerbtn = new QPushButton("developer");
        QPushButton *addscorebtn = new QPushButton("My classes");
        QPushButton *rptbtn = new QPushButton("Learne's report");
        hbottomlayout->addWidget(homeBtn);
        hbottomlayout->addStretch();
        hbottomlayout->addWidget(addscorebtn);
        hbottomlayout->addStretch();
        if (currentUser.role == "DEVELOPER")
        {
            hbottomlayout->addWidget(developerbtn);
            hbottomlayout->addStretch();
        }
        if (!isStatusActive())
        {
            rptbtn->setEnabled(false);
        }
        hbottomlayout->addWidget(rptbtn);
        hbottomlayout->addStretch();
        hbottomlayout->addWidget(logoutbtn);
        builddeveloperpage();

        connect(homeBtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(homepage); });

        connect(addscorebtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(mygradepage); });
        connect(rptbtn, &QPushButton::clicked, this, [this]()
                { if(!isStatusActive())return;
                stack->setCurrentWidget(reportformpage); });
        connect(developerbtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(developerpage); });

        // pages
        SetupMeritPage();
        SetupHomePage();

        stack->addWidget(homepage);
        stack->addWidget(meritpage);
        stack->setCurrentWidget(homepage);
        if (currentUser.role == "DEVELOPER")
        {
            stack->addWidget(developerpage);
        }
        connect(logoutbtn, &QPushButton::clicked, this, &SchoolApp::Logout);
        setCentralWidget(central);
}
void SchoolApp::Logout()
{
        currentUser = {};
        loginStatusLabel->clear();
        isMainUiBuilt = false;
        delete teachermodel;
        teachermodel = nullptr;
        delete grademodel;
        grademodel = nullptr;
        delete exammodel;
        exammodel = nullptr;
        delete subjectmodel;
        subjectmodel = nullptr;

        QWidget *old = takeCentralWidget();

        stack->setParent(this);
        setCentralWidget(stack);
        stack->setCurrentWidget(loginPage);
        if (old)
            old->deleteLater();
        studegrademodels.clear();
        resize(500, 400);
        central = nullptr;
}
QString SchoolApp::setpagestyle()
{
        return R"(
        QWidget {
            background-color: #f4f4f8;
            color: #e0e0e0;
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            font-size: 14px;
        }
        QCheckBox{
            color: #1565c0;
        }
        QPushButton {
            background-color: #1e88e5;
            color: white;
            border: none;
            padding: 8px 16px;
            border-radius: 6px;
        }
        QPushButton:hover {
            background-color: #23c015;
        }
        QLabel {
            font-size: 14px;
            color: #1565c0;
            background-color: #e3f2fd;
            border-radius: 6px;
        }
        QLabel[dark="true"]{
            color: #eaeaea;
        }
        QLineEdit {
            border: 1px solid #cfd8dc;
            padding: 6px 8px;
            border-radius: 4px;
            color: #1f2937;
            background-color: #ffffff;
        }
        QLineEdit:focus{
            border: 2px solid #2d9cdb;
        }
        QLineEdit:disabled{
            background-color: #f2f2f2;
            color: #9ca3af;
        }
        QLineEdit:placeholder{
            color: #9ca3af;
        }
        QComboBox {
            border: 1px solid #cfd8dc;
            color: #263238;
            font-size: 14px;
            padding: 6px 8px;
            border-radius: 4px;
            }
        QTableView {
            background-color: #ffffff;
            border: 1px solid #cfd8dc;
            color: #0e0e0e;
            font-size: 14px;
            gridline-color: #eceff1;
            selection-background-color: #e3f2fd;
        }
        TableView::item {
            padding: 6px 8px;
            border: none;
        }
        QTableView::item:hover {
            background-color: #f1f8ff;
        }
        QHeaderView::section {
            background-color: #2c2c2c;
            padding: 4px;
            border: 1px solid #444;
        }
        QPlainTextEdit {
            background-color: #1f1f1f;
            border: 1px solid #ccc;
            border-radius: 8px;
            padding: 8px;
            font-size: 14px;
            color: #eaeaea;
            font-weight: bold;
        }
        QListView {
            background-color: #ffffff;
            border: 1px solid #cfd8dc;
            color: #0e0e0e;
            font-size: 14px;
            outline: none;
            selection-color: #263238;
            selection-background-color: #e3f2fd;
        }
    )";
}
void SchoolApp::SetupResetPasswordPage()
{
        resetpasswordpage = new QWidget();
        resetpasswordpage->setStyleSheet(R"(
        QWidget {
            background-color: #b6babb;
        }
        QLabel {
            font-size: 14px;
            color: #43688d;
        }
        QLineEdit {
            padding: 8px;
            border: 2px solid #0b0d0e;
            border-radius: 4px;
        }
        QPushButton {
            background-color: #2980b9;
            color: white;
            padding: 8px 16px;
            border: none;
            border-radius: 4px;
        }
        QPushButton:hover {
            background-color: #3498db;
        }
    )");

        QVBoxLayout *vlayout = new QVBoxLayout(resetpasswordpage);
        vlayout->setContentsMargins(50, 80, 50, 50);
        vlayout->setSpacing(16);
        auto *title = new QLabel("Reset Password", resetpasswordpage);
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet("font-size: 24px; font-weight: bold; color: #2c3e50;");

        QLabel *userlabel = new QLabel("Enter your username:", resetpasswordpage);
        QLineEdit *usernameedit = new QLineEdit(resetpasswordpage);
        usernameedit->setPlaceholderText("username@nyol");
        usernameedit->setMaximumWidth(200);

        QLabel *newpasslabel1 = new QLabel("Enter new password:", resetpasswordpage);
        QLineEdit *newpassedit1 = new QLineEdit(resetpasswordpage);
        newpassedit1->setPlaceholderText("New Password");
        newpassedit1->setEchoMode(QLineEdit::Password);
        newpassedit1->setMaximumWidth(200);
        QLabel *newpasslabel2 = new QLabel("Confirm new password:", resetpasswordpage);
        QLineEdit *newpassedit2 = new QLineEdit(resetpasswordpage);
        newpassedit2->setPlaceholderText("Confirm New Password");
        newpassedit2->setEchoMode(QLineEdit::Password);
        newpassedit2->setMaximumWidth(200);
        QPushButton *resetbtn = new QPushButton("Reset Password", resetpasswordpage);
        QPushButton *backbtn = new QPushButton("Back to Login", resetpasswordpage);
        resetbtn->setMaximumWidth(150);
        backbtn->setMaximumWidth(150);
        QLabel *statuslabel = new QLabel(resetpasswordpage);
        statuslabel->setAlignment(Qt::AlignCenter);
        statuslabel->setStyleSheet("color: #e74c3c; min-height: 40px;");

        vlayout->addWidget(title);
        vlayout->addSpacing(20);
        vlayout->addWidget(userlabel, 0, Qt::AlignHCenter);
        vlayout->addWidget(usernameedit, 0, Qt::AlignHCenter);
        vlayout->addSpacing(12);
        vlayout->addWidget(newpasslabel1, 0, Qt::AlignHCenter);
        vlayout->addWidget(newpassedit1, 0, Qt::AlignHCenter);
        vlayout->addSpacing(12);
        vlayout->addWidget(newpasslabel2, 0, Qt::AlignHCenter);
        vlayout->addWidget(newpassedit2, 0, Qt::AlignHCenter);
        vlayout->addSpacing(20);
        vlayout->addWidget(resetbtn, 0, Qt::AlignHCenter);
        vlayout->addWidget(backbtn, 0, Qt::AlignHCenter);
        vlayout->addWidget(statuslabel, 0, Qt::AlignHCenter);

        connect(backbtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(loginPage); });

        connect(resetbtn, &QPushButton::clicked, this, [this, usernameedit, resetbtn, newpassedit1, newpassedit2, statuslabel]()
                {
        statuslabel->clear();
        resetbtn->setEnabled(false);

        std::string username=usernameedit->text().trimmed().toStdString();
        std::string newpass=newpassedit1->text().toStdString();
        std::string confirmpass=newpassedit2->text().toStdString();

        if(username.empty()||newpass.empty()||confirmpass.empty()){
            statuslabel->setText("Please fill in all the fields!");
            resetbtn->setEnabled(true);
            return;
        }
        if(newpass!=confirmpass){
            statuslabel->setText("Passwords do not match!");
            resetbtn->setEnabled(true);
            return;
        }

        auto reply=QMessageBox::question(this,"Confirm Password Reset",
        "Are you sure you want to reset the password for "+QString::fromStdString(username)+"?",
        QMessageBox::Yes|QMessageBox::No);
        if(reply==QMessageBox::No){
            resetbtn->setEnabled(true);
            return;
        }

        QFuture<std::string>future=QtConcurrent::run([this,username,newpass](){
            return client.ResetPassword(username,newpass);
        });
        QFutureWatcher<std::string>*watcher=new QFutureWatcher<std::string>();
        QPointer<QFutureWatcher<std::string>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<std::string>::finished,this,[this,safewatcher,resetbtn,statuslabel](){
            if(!safewatcher)return;
            try{
                std::string msg=safewatcher->future().result();
                if(msg.find("reset failed")!=std::string::npos){
                    statuslabel->setText(QString::fromStdString(msg));
                    resetbtn->setEnabled(true);
                    return;
                }
                QMessageBox::information(this,"Password Reset",QString::fromStdString(msg));
                resetbtn->setEnabled(true);
                statuslabel->clear();
                stack->setCurrentWidget(loginPage);
            }
            catch(const std::runtime_error& e){
                auto msg = QString::fromStdString(e.what());
                if(msg.contains("Network is unreachable")||msg.contains("no route to host")||msg.contains("timed out")||msg.contains("13")){
                    QMessageBox::critical(this,"Password Reset Failed","Network error. Please check your internet connection and try again.");
                    resetbtn->setEnabled(true);
                    return;
                }else if(msg.contains("Connection refused")||msg.contains("handshaker")||msg.contains("failed to connect to all")){
                    QMessageBox::critical(this,"Password Reset Failed","Failed to connect to server. Service is temporarily unavailable, try again later.");
                    resetbtn->setEnabled(true);
                }
                else if(msg.contains("No suitable servers found")){
                    QMessageBox::critical(this,"Password Reset Failed","Failed to connect to server. Service is temporarily unavailable, try again later.");
                    resetbtn->setEnabled(true);
                }
                else{
                QMessageBox::critical(this,"Password Reset Error",QString::fromStdString(e.what()));
                resetbtn->setEnabled(true);
                }
            }
            catch(const std::exception& e){
                QMessageBox::critical(this,"Internal Error","Internal "+QString::fromStdString(std::string(e.what())));
                resetbtn->setEnabled(true);
            }
            catch(...){
                QMessageBox::critical(this,"Error","Unexpected error occured!");
                resetbtn->setEnabled(true);
            }
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });
}
void SchoolApp::buildreportformpage()
{
        reportformpage = new QWidget();

        reportformpage->setStyleSheet(setpagestyle());
        auto *vreportlayout = new QVBoxLayout(reportformpage);

        QLabel *title = new QLabel("View and download the assessment report for every learner.");
        title->setMaximumHeight(50);

        QLabel *grdlabel = new QLabel("Select the grade:");
        QComboBox *gradeselect = new QComboBox();
        gradeselect->setMaximumWidth(200);
        gradeselect->setModel(grademodel);
        auto *hgradebox = new QHBoxLayout();
        hgradebox->addWidget(grdlabel);
        hgradebox->addWidget(gradeselect);
        hgradebox->addStretch();

        QLabel *examlabel = new QLabel("Select the Assesmet");
        QComboBox *examselect = new QComboBox();
        examselect->setMaximumWidth(200);
        examselect->setModel(exammodel);
        auto *hexambox = new QHBoxLayout();
        hexambox->addWidget(examlabel);
        hexambox->addWidget(examselect);
        hexambox->addStretch();

        QLabel *onerptlabel = new QLabel("To view individual assessment report enter the UPI/ADM below:");
        onerptlabel->setMaximumHeight(60);

        auto *hbox = new QHBoxLayout();
        auto *admlabel = new QLabel("Enter the Learner's ADM/UPI NO:");
        auto *adminput = new QLineEdit();
        hbox->addWidget(admlabel);
        hbox->addWidget(adminput);
        hbox->addStretch();
        adminput->setMaximumWidth(100);
        adminput->setPlaceholderText("J234");
        QPushButton *loadonebtn = new QPushButton("download");
        loadonebtn->setMaximumWidth(100);
        hbox->addWidget(loadonebtn);
        hbox->addStretch();

        QLabel *allrptlabel = new QLabel("To download assessment report for all learners click the button below:");
        QPushButton *loadallbtn = new QPushButton("Click here to start downloads");
        allrptlabel->setMaximumHeight(60);

        QPushButton *exitbtn = new QPushButton("Exit");

        vreportlayout->addWidget(title);
        vreportlayout->addLayout(hgradebox);
        vreportlayout->addLayout(hexambox);
        vreportlayout->addWidget(onerptlabel);
        vreportlayout->addLayout(hbox);
        vreportlayout->addWidget(allrptlabel);
        vreportlayout->addWidget(loadallbtn);
        vreportlayout->addWidget(exitbtn);

        gradeselect->setCurrentIndex(-1);
        examselect->setCurrentIndex(-1);

        connect(exitbtn, &QPushButton::clicked, this, [this, adminput, gradeselect, examselect]()
                {
        if(adminput)adminput->clear();
        gradeselect->setCurrentIndex(-1);
        examselect->setCurrentIndex(-1);
        stack->setCurrentWidget(homepage); });
        connect(loadonebtn, &QPushButton::clicked, this, [this, loadonebtn, loadallbtn, adminput, gradeselect, examselect]()
                {
                loadonebtn->setEnabled(false);
                loadallbtn->setEnabled(false);
                QString adm = adminput->text().trimmed();
                std::string assmnt = examselect->currentText().toStdString();
                MeritListModel *studentmodel = new MeritListModel(this,school_details.category.toStdString());
                bool analysed = false;

                if (adm.isEmpty())
                {
                    QMessageBox::warning(this, "Input Error", "Please enter the learner's ADM/UPI number!");
                    loadonebtn->setEnabled(true);
                    return;
                }
                int grdidx = gradeselect->currentIndex();
                int assidx = examselect->currentIndex();
                if (grdidx < 0 || assidx < 0)
                {
                    QMessageBox::warning(this, "Selection Error", "Please select a grade and an assessment!");
                    loadonebtn->setEnabled(true);
                    return;
                }
                bool full = false;
                bool combined=false;
                std::vector<School::exam_weight>exams_to_combine={};
                Return_Grade grd = grademodel->getGradeAt(grdidx);
                studentmodel->setGrade(grd);
                for (const auto &ex : grd.exams())
                {
                    if (ex.exam_name() == assmnt)
                    {
                        combined=ex.combined_exam();
                        analysed=ex.analysed();
                        full = ex.full_paper();
                        if(ex.combined_exam()){
                            for(const auto& r:ex.combinedexams()){
                                School::exam_weight ass;
                                ass.set_exam_name(r.exam_name());
                                ass.set_weight(r.weight());
                                exams_to_combine.push_back(ass);
                            }

                        }
                        break;
                    }
                }
                
                if (!analysed)
                {
                    QMessageBox::warning(this, "failed", "reportcard is not available, assessment analysis still pending!");
                    loadonebtn->setEnabled(true);
                    return;
                }
                if(combined){
                    for(auto& c_exam:exams_to_combine){
                        for(const auto& item:grd.exams()){
                            if(c_exam.exam_name()==item.exam_name()){
                                c_exam.set_full_paper(item.full_paper());
;                            }
                        }
                    }
                }

                TermDates t_dated={};
                auto term_dates=QMessageBox::question(this,"Term Dates","Would you like to include term dates in the report?",
                QMessageBox::Yes|QMessageBox::No);
                if(term_dates==QMessageBox::Yes){
                    t_dated.closing_date=QInputDialog::getText(this,"Closing Date","Enter the closing date for the term (e.g., 31st Mar 2026):",QLineEdit::Normal,"");
                    t_dated.start_date=QInputDialog::getText(this,"Opening Date","Enter the opening date for the term (e.g., 1st Jan 2026):",QLineEdit::Normal,"");
                    t_dated.include_dates=true;
                }
                auto rank=QMessageBox::question(this,"Rankings","Would you like to include ranking in the report?",
                QMessageBox::Yes|QMessageBox::No);
                if(rank==QMessageBox::Yes){
                    t_dated.show_rank=true;
                }

                QProgressDialog *progress =new QProgressDialog("Generating academic report...", QString(), 0, 0, this);
                progress->setWindowTitle("Please wait");
                progress->setWindowModality(Qt::ApplicationModal);
                progress->setCancelButton(nullptr);
                progress->setMinimumDuration(0);
                progress->show();
                
                LoadStudentsScores(grd.name(), assmnt, studentmodel, full,[=,this](bool success){
                    if(!success){
                            progress->close();
                            progress->deleteLater();
                            QMessageBox::warning(this,"Failed!","Request failed, try again later!");
                            loadallbtn->setEnabled(true);
                            loadonebtn->setEnabled(true);
                            return;
                        } 

                int studidx = studentmodel->getindexbyUPI(adm.toStdString());
                if (studidx < 0)
                {
                    QMessageBox::warning(this, "Learner error", QString::number(studidx) + " The Adm/Upi no entered does not exist in the Assesment record requested!");
                    loadonebtn->setEnabled(true);
                    return;
                }
                const Studentmerit &student = studentmodel->getStudentAt(studidx);
                int total = studentmodel->rowCount();
                Return_Grade updatedgrd=grd;
                updatedgrd.set_total_learners(total);

                Generate_StudentReport(student, updatedgrd, assmnt,t_dated);
                progress->close();
                progress->deleteLater();
                QMessageBox::information(this, "complete", "download is complete");
                loadonebtn->setEnabled(true);
                loadallbtn->setEnabled(true);

                if (adminput)adminput->clear();
                gradeselect->setCurrentIndex(-1);
                examselect->setCurrentIndex(-1);
            },exams_to_combine);
                return; });

        connect(loadallbtn, &QPushButton::clicked, this, [this, loadallbtn, loadonebtn, gradeselect, examselect]()
                {
                loadallbtn->setEnabled(false);
                loadonebtn->setEnabled(false);
                std::string assmnt = examselect->currentText().toStdString();

                int grdidx = gradeselect->currentIndex();
                int assidx = examselect->currentIndex();

                if (grdidx < 0 || assidx < 0)
                {
                    QMessageBox::warning(this,"Selection Error","Please select a grade and an assessment!");
                    loadallbtn->setEnabled(true);
                    return;
                }

                Return_Grade grd = grademodel->getGradeAt(grdidx);
                bool analysed = false;
                bool full = false;
                bool combine=false;
                std::vector<School::exam_weight>exams_c={};

                for (const auto &exa : grd.exams())
                {
                    if (assmnt == exa.exam_name() && exa.analysed())
                    {
                        analysed = true;
                        combine=exa.combined_exam();
                        full = exa.full_paper();
                        if(exa.combined_exam()){
                            for(const auto& item:exa.combinedexams()){
                                School::exam_weight assess;
                                assess.set_exam_name(item.exam_name());
                                assess.set_weight(item.weight());
                                exams_c.push_back(assess);
                            }
                        }
                        break;
                    }
                }

                if (!analysed)
                {
                    QMessageBox::warning(this,"failed","reportcards are not available, assessment analysis still pending!");

                    loadallbtn->setEnabled(true);
                    return;
                }
                if(combine){
                    for(auto& element:exams_c){
                        for(const auto& item:grd.exams()){
                            if(element.exam_name()==item.exam_name()){
                                element.set_full_paper(item.full_paper());
                            }
                        }
                    }
                }
                TermDates t_dated={};
                auto term_dates=QMessageBox::question(this,"Term Dates","Would you like to include term dates in the report?",
                QMessageBox::Yes|QMessageBox::No);
                if(term_dates==QMessageBox::Yes){
                    t_dated.closing_date=QInputDialog::getText(this,"Closing Date","Enter the closing date for the term (e.g., 31st Mar 2026):",QLineEdit::Normal,"");
                    t_dated.start_date=QInputDialog::getText(this,"Opening Date","Enter the opening date for the term (e.g., 1st Jan 2026):",QLineEdit::Normal,"");
                    t_dated.include_dates=true;
                }
                auto rank=QMessageBox::question(this,"Rankings","Would you like to include ranking in the report?",
                QMessageBox::Yes|QMessageBox::No);
                if(rank==QMessageBox::Yes){
                    t_dated.show_rank=true;
                }

                // Loading dialog
                QProgressDialog *progress =new QProgressDialog("Generating reports...", QString(), 0, 0, this);

                progress->setWindowTitle("Please wait");
                progress->setWindowModality(Qt::ApplicationModal);
                progress->setCancelButton(nullptr);
                progress->setMinimumDuration(0);
                progress->show();

                    MeritListModel* studentmodel=new MeritListModel(this,school_details.category.toStdString());
                    studentmodel->setGrade(grd);
                    // Background task
                    LoadStudentsScores(grd.name(),assmnt,studentmodel,full,[=,this](bool success){
                        if(!success){
                            progress->close();
                            progress->deleteLater();
                            QMessageBox::warning(this,"Failed!","Failed to load Student scores");
                            loadallbtn->setEnabled(true);
                            loadonebtn->setEnabled(true);
                            return;
                        }
                        int total = studentmodel->rowCount();
                        if (total == 0)
                        {
                            loadallbtn->setEnabled(true);
                            progress->close();
                            progress->deleteLater();
                            QMessageBox::warning(this,"No data","No students found for the selected grade and assessment!");

                            return;
                        }
                        Return_Grade updatedGrd = grd;
                        updatedGrd.set_total_learners(total);
                        int count = 0;

                        for (int i = 0; i < total; ++i)
                        {
                            const Studentmerit &student =studentmodel->getStudentAt(i);
                            Generate_StudentReport(student,updatedGrd,assmnt,t_dated);
                            count++;
                        }
                        auto result=QString::number(count);
                        progress->close();
                        progress->deleteLater();
                        QMessageBox::information(this,"Complete","Download complete for "+result+" students");
                         loadallbtn->setEnabled(true);
                         loadonebtn->setEnabled(true);

                        gradeselect->setCurrentIndex(-1);
                        examselect->setCurrentIndex(-1);
                    },exams_c); });
}
void SchoolApp::adaptiveScreenSize()
{

#ifdef Q_OS_ANDROID
        this->showMaximized();
#else
        QScreen *screen = QGuiApplication::primaryScreen();
        if (screen)
        {
            QRect availgeom = screen->availableGeometry();
            int w = qRound(availgeom.width() * 0.50);
            int h = qRound(availgeom.height() * 0.50);

            resize(qMax(w, 600), qMax(h, 500));
            move(availgeom.center() - frameGeometry().center());
        }
        else
        {
            resize(600, 500);
        }
#endif
}
void SchoolApp::Generate_StudentReport(const Studentmerit &student, const Return_Grade &grade, const std::string &exam,const TermDates& t_dated)
{
        QColor headerBg(220, 235, 250);
        QColor rowAlt(245, 247, 250);
        QColor border(120, 120, 120);
        QColor text(40, 40, 40);
        QColor headerText(30, 58, 95);
        std::string category = school_details.category.toStdString();
        QString current_year = QDate::currentDate().toString("yyyy");

        int total_subs = static_cast<int>(grade.subjects_size());
        int out_of = (total_subs * 100);

        QString reportname = QString::fromStdString(student.name + "_" + exam + "_report.pdf");
        QString gradename = QString::fromStdString(grade.name());
        QString grd_category = QString::fromStdString(School::Category_Name(grade.level()));

        std::string exam1{"ass1"}, exam2{"ass2"};
        int weight1{}, weight2{};
        if (!student.combined_subjects.empty())
        {
            for (const auto &grd : grade.exams())
            {
                if (grd.exam_name() == exam)
                {
                    std::vector<std::pair<std::string, int>> temp_exam;
                    for (const auto &c : grd.combinedexams())
                    {
                        temp_exam.emplace_back(c.exam_name(), c.weight());
                    }
                    if (!temp_exam.empty())
                    {
                        exam1 = temp_exam[0].first;
                        weight1 = temp_exam[0].second;
                        exam2 = temp_exam[1].first;
                        weight2 = temp_exam[1].second;
                    }
                    break;
                }
            }
        }

        auto savepath = reportpdfpath(reportname);

        QPdfWriter pdf(savepath);
        pdf.setPageSize(QPageSize(QPageSize::A4));

        QPainter painter(&pdf);
        painter.setRenderHint(QPainter::TextAntialiasing);

        int pageWidth = pdf.width();
        const int margin = 100;

        /* ======= TITLE ======= */
        int titleY = 72;
        painter.setFont(QFont("Arial", 16, QFont::Bold));
        painter.setPen(QColor(30, 58, 95));

        QFontMetrics fm(painter.font());

        painter.drawText(QRect(margin, titleY, pageWidth - 2 * margin, fm.height()), Qt::AlignCenter, school_details.name);
        titleY += fm.height() + 10;
        painter.setFont(QFont("Arial", 13));
        painter.drawText(QRect(margin, titleY, pageWidth - 2 * margin, fm.height()), Qt::AlignCenter, school_details.address);
        QFont font("Arial", 12);
        font.setItalic(true);
        painter.setFont(font);
        titleY += fm.height() + 10;
        painter.drawText(QRect(margin, titleY, pageWidth - 2 * margin, fm.height()), Qt::AlignCenter, "MOTTO: " + school_details.motto);
        titleY += fm.height() + 10;
        painter.drawText(QRect(margin, titleY, pageWidth - 2 * margin, fm.height()), Qt::AlignCenter, school_details.email);

        //=========sub header=========
        int h2y = titleY + 550;
        painter.setPen(QColor(30, 58, 95));
        painter.setFont(QFont("Verdana", 14, QFont::Bold));
        painter.drawRect(margin, h2y, pageWidth - 2 * margin, fm.height());
        painter.drawText(QRect(margin + 300, h2y, pageWidth - 2 * margin, fm.height() + 20), Qt::AlignCenter,
                         "LEARNER'S ACADEMIC ASSESSMENT REPORT FORM");

        // ======= STUDENT INFO =======

        int lineHeight = fm.height();
        int infoY = h2y + 500;
        painter.setPen(QColor(40, 40, 40));
        painter.setFont(QFont("Arial", 12));

        painter.drawText(QRect(margin, infoY, pageWidth - 2 * margin, lineHeight),
                         Qt::AlignLeft | Qt::AlignVCenter, "NAME: " + QString::fromStdString(student.name));
        infoY += lineHeight;

        painter.drawText(QRect(margin, infoY, pageWidth - 2 * margin, lineHeight),
                         Qt::AlignLeft | Qt::AlignVCenter, "GRADE: " + QString::fromStdString(grade.name()));
        painter.drawText(QRect(margin + 3000, infoY, pageWidth - 2 * margin, lineHeight),
                         Qt::AlignLeft | Qt::AlignVCenter, "ASSMNT: " + QString::fromStdString(exam));

        infoY += lineHeight;

        painter.drawText(QRect(margin, infoY, pageWidth - 2 * margin, lineHeight),
                         Qt::AlignLeft | Qt::AlignVCenter, "ADM NO: " + QString::fromStdString(student.upi));
        QString admText = "ADM NO: " + QString::fromStdString(student.upi);
        int admwidth = fm.horizontalAdvance(admText);

        painter.drawText(QRect(margin + admwidth + 400, infoY, pageWidth - 2 * margin, lineHeight),
                         Qt::AlignLeft | Qt::AlignVCenter, "YEAR: " + current_year);

        infoY += 2 * lineHeight;

        /* ======= TABLE HEADER ======= */
        int summaryY = 0;
        if (school_details.category == "SECONDARY")
        {
            int tableY = infoY + 100;
            const int rowHeight = 350;

            int tableWidth = pageWidth - 2 * margin;
            int col1 = tableWidth * 0.30;                        // Learning Areas
            int col2 = tableWidth * 0.10;                        // Scores
            int col3 = tableWidth * 0.10;                        // Grade
            int col4 = tableWidth * 0.30;                        // comments
            int col5 = tableWidth - (col1 + col2 + col3 + col4); // Subject teacher
            painter.fillRect(margin, tableY, tableWidth, rowHeight, headerBg);
            // Borders
            painter.setPen(border);
            painter.drawRect(margin, tableY, col1, rowHeight);
            painter.drawRect(margin + col1, tableY, col2, rowHeight);
            painter.drawRect(margin + col1 + col2, tableY, col3, rowHeight);
            painter.drawRect(margin + col1 + col2 + col3, tableY, col4, rowHeight);
            painter.drawRect(margin + col1 + col2 + col3 + col4, tableY, col5, rowHeight);

            // Header text
            painter.setFont(QFont("Arial", 12, QFont::Bold));
            painter.setPen(headerText);
            painter.drawText(QRect(margin + 10, tableY, col1 - 20, rowHeight),
                             Qt::AlignLeft | Qt::AlignVCenter, "SUBJECTS");
            painter.drawText(QRect(margin + col1, tableY, col2, rowHeight),
                             Qt::AlignCenter | Qt::AlignVCenter, " MARKS");
            painter.drawText(QRect(margin + col1 + col2, tableY, col3, rowHeight),
                             Qt::AlignCenter | Qt::AlignVCenter, "GRADE");
            painter.drawText(QRect(margin + col1 + col2 + col3, tableY, col4, rowHeight),
                             Qt::AlignCenter | Qt::AlignVCenter, "COMMENTS");
            painter.drawText(QRect(margin + col1 + col2 + col3 + col4, tableY, col5, rowHeight),
                             Qt::AlignCenter | Qt::AlignVCenter, "TEACHERS");
            tableY += rowHeight + 30;

            painter.setFont(QFont("Arial", 11));
            painter.setPen(text);
            int currentY = tableY;
            std::vector<std::pair<int, std::string>> subs_order;
            std::map<std::string, int> map_subject;
            map_subject = {{"English", 101}, {"Kiswahili", 102}, {"Mathematics", 121}, {"Biology", 231}, {"Physics", 232}, {"Chemistry", 233}, {"History and Government", 311}, {"Geography", 312}, {"Christian Religious Education", 313}, {"Agriculture", 443}, {"Business Studies", 565}};
            for (const auto &sub : grade.subjects())
            {
                auto it = map_subject.find(sub.subject());
                if (it != map_subject.end())
                {
                    subs_order.emplace_back(it->second, sub.subject());
                }
            }
            std::sort(subs_order.begin(), subs_order.end(), [](const auto &a, const auto &b)
                      { return a.first < b.first; });
            for (const auto &sub : subs_order)
            {
                for (int i = 0; i < static_cast<int>(student.subjects.size()); ++i)
                {
                    if (student.subjects[i].subject != sub.second)
                        continue;
                    QColor bg = (i % 2 == 0) ? Qt::white : rowAlt;
                    painter.fillRect(margin, currentY, tableWidth, rowHeight, bg);
                    painter.setPen(border);

                    // Table border
                    painter.drawRect(margin, currentY, col1, rowHeight);
                    painter.drawRect(margin + col1, currentY, col2, rowHeight);
                    painter.drawRect(margin + col1 + col2, currentY, col3, rowHeight);
                    painter.drawRect(margin + col1 + col2 + col3, currentY, col4, rowHeight);
                    painter.drawRect(margin + col1 + col2 + col3 + col4, currentY, col5, rowHeight);
                    painter.setPen(text);

                    // subject
                    painter.drawText(QRect(margin + 10, currentY, col1 - 20, rowHeight + 20),
                                     Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
                                     QString::fromStdString(student.subjects[i].subject));
                    // marks
                    QString scoreText = (student.subjects[i].marks >= 0) ? QString::number(student.subjects[i].marks) : "";
                    painter.drawText(QRect(margin + col1, currentY, col2, rowHeight + 20),
                                     Qt::AlignCenter | Qt::AlignVCenter, scoreText);
                    // Grade
                    painter.drawText(QRect(margin + col1 + col2, currentY, col3, rowHeight + 20),
                                     Qt::AlignCenter | Qt::AlignVCenter, QString::fromStdString(student.subjects[i].level));
                    // Comments
                    painter.drawText(QRect(margin + col1 + col2 + col3 + 100, currentY, col4, rowHeight + 20),
                                     Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
                                     QString::fromStdString(student.subjects[i].get_level(category)));
                    // Teacher
                    for (const auto &subt : grade.l_areas())
                    {
                        if (subt.subject() == student.subjects[i].subject)
                        {
                            painter.drawText(QRect(margin + col1 + col2 + col3 + col4 + 100, currentY, col5, rowHeight + 20),
                                             Qt::AlignLeft | Qt::AlignVCenter, QString::fromStdString(subt.teacher_name()));
                            break;
                        }
                    }
                    currentY += rowHeight;
                }
            }

            // Summary
            summaryY = currentY + 400;
            painter.setPen(QColor(34, 139, 34));
            painter.setFont(QFont("Arial", 11, QFont::Bold));
            QFontMetrics smfm(painter.font());
            int txtwidth = smfm.horizontalAdvance("Total Marks: out of " + QString::number(student.total_marks(category)));
            QString outof = " out of " + QString::number(700);
            painter.drawText(QRect(margin + 50, summaryY, txtwidth + 1000, lineHeight),
                             Qt::AlignLeft | Qt::AlignVCenter, "Total Marks: " + QString::number(student.total_marks(category)) + outof);
            summaryY += 350;
            // Draw Point

            QString tostr = QString::number(7 * 12);
            txtwidth = smfm.horizontalAdvance("Points: 64/72");
            painter.drawText(QRect(margin + 300, summaryY, txtwidth + 2000, lineHeight),
                             Qt::AlignLeft | Qt::AlignVCenter, "Points: " + QString::number(student.total_points(category)) + " out of " + tostr);
            summaryY += 350;

            // Draw Average Grade
            painter.drawText(QRect(margin + 600, summaryY, tableWidth, lineHeight),
                             Qt::AlignLeft | Qt::AlignVCenter, "Mean Grade: " + QString::fromStdString(student.average_level(category).first));
            summaryY += 400;
            if (t_dated.show_rank)
            {
                // Draw Student's Rank
                painter.drawText(QRect(margin + 1350, summaryY, tableWidth, lineHeight),
                                 Qt::AlignLeft | Qt::AlignVCenter, "Rank: " + QString::number(student.rank) + " out of " + QString::number(grade.total_learners()));
                summaryY += 400;
            }
        }
        else
        {
            int tableY = infoY + 100;
            const int rowHeight = 350;

            int tableWidth = pageWidth - 2 * margin;
            int col1 = (tableWidth * 0.30) - 200;
            int c_col1 = col1 - 200;        // Learning Areas
            int col2 = (tableWidth * 0.10); // Scores
            int c_col2 = col2 + 1200;
            int col3 = tableWidth * 0.30; // Level
            int c_col3 = col3 - 300;
            int col4 = tableWidth - (col1 + col2 + col3); // Teacher
            int c_col4 = tableWidth - (c_col1 + c_col2 + c_col3);

            // Header background
            if (grd_category == "JUNIOR")
            {
                if (student.combined_subjects.empty())
                {
                    painter.fillRect(margin, tableY, tableWidth, rowHeight, headerBg);
                }
                else
                {
                    painter.fillRect(margin, tableY, tableWidth, rowHeight * 2, headerBg);
                }
            }
            else
            {
                if (student.combined_subjects.empty())
                {
                    painter.fillRect(margin, tableY, margin + col1 + col2 + col3, rowHeight, headerBg);
                }
                else
                {
                    painter.fillRect(margin, tableY, margin + col1 + col2 + col3, rowHeight * 2, headerBg);
                }
            }
            if (student.combined_subjects.empty())
            {
                // Borders
                painter.setPen(border);
                painter.drawRect(margin, tableY, col1, rowHeight);
                painter.drawRect(margin + col1, tableY, col2, rowHeight);
                painter.drawRect(margin + col1 + col2, tableY, col3, rowHeight);
                if (grd_category == "JUNIOR")
                {
                    painter.drawRect(margin + col1 + col2 + col3, tableY, col4, rowHeight);
                }
            }
            else
            {
                // Borders
                int maxcol = c_col2 / 3;
                painter.setPen(border);
                painter.drawRect(margin, tableY, c_col1, rowHeight * 2);
                painter.drawRect(margin + c_col1, tableY, maxcol, rowHeight * 2);
                painter.drawRect(margin + c_col1 + maxcol, tableY, maxcol, rowHeight * 2);
                painter.drawRect(margin + c_col1 + (maxcol * 2), tableY, maxcol, rowHeight * 2);
                painter.drawRect(margin + c_col1 + c_col2, tableY, c_col3, rowHeight * 2);
                if (grd_category == "JUNIOR")
                {
                    painter.drawRect(margin + c_col1 + c_col2 + c_col3, tableY, c_col4, rowHeight * 2);
                }
            }

            // Header text
            painter.setFont(QFont("Arial", 12, QFont::Bold));
            painter.setPen(headerText);

            if (student.combined_subjects.empty())
            {
                painter.drawText(QRect(margin + 20, tableY, col1 - 20, rowHeight),
                                 Qt::AlignLeft | Qt::AlignVCenter, "Learning Areas");

                painter.drawText(QRect(margin + col1, tableY, col2, rowHeight),
                                 Qt::AlignCenter | Qt::AlignVCenter, "Scores");

                painter.drawText(QRect(margin + col1 + col2, tableY, col3, rowHeight),
                                 Qt::AlignCenter | Qt::AlignVCenter, "Level");

                if (grd_category == "JUNIOR")
                {
                    painter.drawText(QRect(margin + col1 + col2 + col3, tableY, col4, rowHeight),
                                     Qt::AlignCenter | Qt::AlignVCenter, "Teacher");
                }
                tableY += rowHeight;
            }
            else
            {
                int cmax = c_col2 / 3;
                painter.drawText(QRect(margin + 20, tableY, c_col1, rowHeight * 2),
                                 Qt::AlignLeft | Qt::AlignVCenter, "Learning Areas");
                std::string n = exam1.substr(0, exam1.find(' '));
                for (auto &ch : n)
                {
                    ch = std::tolower(static_cast<unsigned char>(ch));
                }
                QString ass1 = QString::fromStdString(n) + " " + QString::number(weight1) + "%";
                painter.drawText(QRect(margin + c_col1, tableY, cmax, rowHeight * 2),
                                 Qt::AlignCenter | Qt::AlignVCenter | Qt::TextWordWrap, ass1);
                std::string m = exam2.substr(0, exam2.find(' '));
                for (auto &ch : m)
                {
                    ch = std::tolower(static_cast<unsigned char>(ch));
                }
                QString ass2 = QString::fromStdString(m) + " " + QString::number(weight2) + "%";
                painter.drawText(QRect(margin + c_col1 + cmax, tableY, cmax, rowHeight * 2),
                                 Qt::AlignCenter | Qt::AlignVCenter | Qt::TextWordWrap, ass2);

                painter.drawText(QRect(margin + c_col1 + (cmax * 2), tableY, cmax, rowHeight),
                                 Qt::AlignCenter | Qt::AlignVCenter, "Score");

                painter.drawText(QRect(margin + c_col1 + c_col2, tableY, c_col3, rowHeight),
                                 Qt::AlignCenter | Qt::AlignVCenter, "Level");

                if (grd_category == "JUNIOR")
                {
                    painter.drawText(QRect(margin + c_col1 + c_col2 + c_col3, tableY, c_col4, rowHeight),
                                     Qt::AlignCenter | Qt::AlignVCenter, "Teacher");
                }
                tableY += (rowHeight * 2);
            }
            // TABLE ROWS
            int colwidth = tableWidth / 3;
            painter.setFont(QFont("Arial", 10));
            painter.setPen(text);

            int currentY = tableY;
            if (!student.combined_subjects.empty())
            {
                std::map<std::string, int> exam1_map;
                std::map<std::string, int> exam2_map;
                for (const auto &ele : student.combined_subjects)
                {
                    if (ele.exam_name == exam1)
                    {
                        exam1_map[ele.subject] = ele.marks;
                    }
                    else if (ele.exam_name == exam2)
                    {
                        exam2_map[ele.subject] = ele.marks;
                    }
                }
                std::map<int, QString> map_subject_order = {{911, "Creative Arts & Sports"}, {912, "Pre-technical Studies"}, {901, "English"}, {902, "Kiswahili"}, {906, "Agriculture"}, {903, "Mathematics"}, {905, "Integrated Science"}, {908, "Christian Religious Education"}, {907, "Social Studies"}, {1, "English Language Activities"}, {2, "Kiswahili Language Activities"}, {3, "Mathematical Activities"}, {4, "Science & Technology"}, {5, "Agriculture & Nutrition"}, {7, "Christian Religious Activities"}, {8, "Creative Activites"}, {9, "Environmental Activities"}};
                for (const auto &p : map_subject_order)
                {
                    auto item1 = exam1_map.find(p.second.toStdString());
                    auto item2 = exam2_map.find(p.second.toStdString());
                    if (item1 == exam1_map.end() && item2 == exam2_map.end())
                        continue;
                    int i = 0;
                    QColor bg = (i % 2 == 0) ? Qt::white : rowAlt;
                    painter.fillRect(margin, currentY, tableWidth, rowHeight, bg);
                    painter.setPen(border);
                    int mxc = c_col2 / 3;

                    painter.drawRect(margin, currentY, c_col1, rowHeight);
                    painter.drawRect(margin + c_col1, currentY, mxc, rowHeight);
                    painter.drawRect(margin + c_col1 + mxc, currentY, mxc, rowHeight);
                    painter.drawRect(margin + c_col1 + (mxc * 2), currentY, mxc, rowHeight);
                    painter.drawRect(margin + c_col1 + c_col2, currentY, c_col3, rowHeight);
                    if (grd_category == "JUNIOR")
                    {
                        painter.drawRect(margin + c_col1 + c_col2 + c_col3, currentY, c_col4, rowHeight);
                    }

                    painter.setPen(text);
                    // learning areas
                    int rowstat = margin;
                    painter.drawText(QRect(rowstat + 20, currentY, c_col1, rowHeight),
                                     Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
                                     p.second);
                    rowstat += c_col1;
                    // score1
                    QString scoreText1 = (item1->second >= 0) ? QString::number(item1->second) : "";
                    int scol = fm.horizontalAdvance(scoreText1);
                    painter.drawText(QRect(rowstat, currentY, scol, rowHeight), Qt::AlignHCenter | Qt::AlignVCenter, scoreText1);
                    rowstat += mxc;
                    // score 2
                    QString scoreText2 = (item2->second >= 0) ? QString::number(item2->second) : "";
                    int scol2 = fm.horizontalAdvance(scoreText2);
                    painter.drawText(QRect(rowstat, currentY, scol2, rowHeight), Qt::AlignHCenter | Qt::AlignVCenter, scoreText2);
                    rowstat += mxc;
                    // average score
                    for (const auto &ele : student.subjects)
                    {
                        if (ele.subject == p.second.toStdString())
                        {
                            QString score = (ele.marks >= 0) ? QString::number(ele.marks) : "";
                            int wid = fm.horizontalAdvance(score);
                            painter.drawText(QRect(rowstat, currentY, wid, rowHeight), Qt::AlignHCenter | Qt::AlignVCenter, score);
                            rowstat += mxc;
                            // level
                            int levwid = fm.horizontalAdvance(QString::fromStdString(ele.get_level(category)));
                            painter.drawText(QRect(rowstat + 40, currentY, levwid, rowHeight),
                                             Qt::AlignLeft | Qt::AlignVCenter, QString::fromStdString(ele.get_level(category)));
                            rowstat += c_col3;
                        }
                    }
                    // Subject teacher
                    if (grd_category == "JUNIOR")
                    {
                        for (const auto &subt : grade.l_areas())
                        {
                            if (subt.subject() == p.second.toStdString())
                            {
                                painter.drawText(QRect(rowstat + 30, currentY, c_col4, rowHeight),
                                                 Qt::AlignLeft | Qt::AlignVCenter, QString::fromStdString(subt.teacher_name()));
                                break;
                            }
                        }
                    }
                    currentY += rowHeight;
                    i++;
                }
            }
            else
            {

                for (int i = 0; i < static_cast<int>(student.subjects.size()); ++i)
                {
                    QColor bg = (i % 2 == 0) ? Qt::white : rowAlt;
                    painter.fillRect(margin, currentY, tableWidth, rowHeight, bg);
                    painter.setPen(border);

                    // borders
                    painter.drawRect(margin, currentY, col1, rowHeight);
                    painter.drawRect(margin + col1, currentY, col2, rowHeight);
                    painter.drawRect(margin + col1 + col2, currentY, col3, rowHeight);
                    if (grd_category == "JUNIOR")
                    {
                        painter.drawRect(margin + col1 + col2 + col3, currentY, col4, rowHeight);
                    }

                    painter.setPen(text);

                    // Learning Area
                    painter.drawText(QRect(margin + 30, currentY, col1 - 20, rowHeight),
                                     Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
                                     QString::fromStdString(student.subjects[i].subject));

                    // Score
                    QString scoreText = (student.subjects[i].marks >= 0) ? QString::number(student.subjects[i].marks) : "";
                    painter.drawText(QRect(margin + col1, currentY, col2, rowHeight),
                                     Qt::AlignHCenter | Qt::AlignVCenter, scoreText);

                    // Level
                    painter.drawText(QRect(margin + col1 + col2 + 50, currentY, col3, rowHeight),
                                     Qt::AlignLeft | Qt::AlignVCenter,
                                     QString::fromStdString(student.subjects[i].get_level(category)));

                    // Teacher
                    if (grd_category == "JUNIOR")
                    {
                        for (const auto &subt : grade.l_areas())
                        {
                            if (subt.subject() == student.subjects[i].subject)
                            {
                                painter.drawText(QRect(margin + col1 + col2 + col3 + 50, currentY, col4, rowHeight),
                                                 Qt::AlignLeft | Qt::AlignVCenter, QString::fromStdString(subt.teacher_name()));
                                break;
                            }
                        }
                    }
                    currentY += rowHeight;
                }
            }

            /* ======= SUMMARY ======= */
            summaryY = currentY + 400;
            painter.setPen(QColor(34, 139, 34));
            painter.setFont(QFont("Arial", 11, QFont::Bold));
            QFontMetrics smfm(painter.font());
            int txtwidth = smfm.horizontalAdvance("Total Marks: out of " + QString::number(student.total_marks(category)));
            QString outof = " out of " + QString::number(out_of);

            painter.drawText(QRect(margin + 50, summaryY, txtwidth + 1000, lineHeight),
                             Qt::AlignLeft | Qt::AlignVCenter, "Total Marks: " + QString::number(student.total_marks(category)) + outof);
            summaryY += 350;

            if (grade.level() == School::Category::JUNIOR)
            {
                int tpoints = total_subs * 8;
                QString tostr = QString::number(tpoints);
                txtwidth = smfm.horizontalAdvance("Points: 64/72");
                painter.drawText(QRect(margin + 450, summaryY, txtwidth + 2000, lineHeight),
                                 Qt::AlignLeft | Qt::AlignVCenter, "Points: " + QString::number(student.total_points(category)) + " out of " + tostr);
                summaryY += 350;
            }

            txtwidth = smfm.horizontalAdvance(QString::fromStdString(student.average_level(category).second));
            painter.drawText(QRect(margin + 900, summaryY, txtwidth + 2000, lineHeight), Qt::AlignLeft | Qt::AlignVCenter,
                             "Average Level: " + QString::fromStdString(student.average_level(category).second));
            summaryY += 400;
            if (t_dated.show_rank)
            {
                txtwidth = smfm.horizontalAdvance("Rank: 3 out of 40");
                painter.drawText(QRect(margin + 1350, summaryY, txtwidth + 150, lineHeight),
                                 Qt::AlignLeft | Qt::AlignVCenter, "Rank: " + QString::number(student.rank) + " out of " + QString::number(grade.total_learners()));
                summaryY += 400;
            }
        }

        /* ======= SIGNATURES ======= */
        int signY = summaryY + 400;
        painter.setPen(QColor(30, 58, 95));
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(margin + 4000, signY, "Remarks");
        signY += 400;

        painter.setPen(QColor(40, 40, 40));
        painter.setFont(QFont("Arial", 11));

        painter.drawText(QRect(margin, signY, pageWidth - 2000, lineHeight + 30), Qt::AlignLeft | Qt::AlignVCenter,
                         QString::fromStdString(grade.grade_teacher_name()) + "- Class Teacher");
        signY += lineHeight;

        painter.drawText(QRect(margin, signY, pageWidth - 2000, 500), Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
                         teacher_comment(student.average_level(category).first));
        signY += 500;

        painter.drawText(QRect(margin, signY, pageWidth - 2 * 72, lineHeight),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         "Sign:_________________");
        signY += lineHeight + 300;

        QString hoi = (school_details.category == "SECONDARY") ? "Principal" : "HeadTeacher";
        painter.drawText(QRect(margin, signY, 3000, lineHeight), Qt::AlignLeft | Qt::AlignVCenter, school_details.school_head + ": " + hoi);
        signY += lineHeight;
        painter.drawText(QRect(margin, signY + 100, pageWidth - 3000, lineHeight + 30), Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
                         headteacher_comment(student.average_level(category).first));
        signY += 800;

        painter.drawText(QRect(margin, signY, pageWidth - 2 * 72 - 350, lineHeight),
                         Qt::AlignLeft | Qt::AlignVCenter, "Sign_________________");

        if (t_dated.include_dates)
        {
            QFontMetrics sm(painter.font());
            signY += lineHeight + 300;
            painter.drawText(QRect(margin, signY, pageWidth, lineHeight),
                             Qt::AlignLeft | Qt::AlignVCenter, "Closing Date: " + t_dated.closing_date);
            int clwidth = sm.horizontalAdvance("Closing Date: " + t_dated.closing_date);
            painter.drawText(QRect(margin + clwidth + 500, signY, pageWidth - 2 * margin, lineHeight),
                             Qt::AlignLeft| Qt::AlignVCenter, "Opening Date: " + t_dated.start_date);
        }
        painter.end();
}
QString SchoolApp::reportpdfpath(const QString &fileNam)
{
        QString safeName = fileNam;
        QString fileName = safeName.replace(QRegularExpression("[^\\w\\s.-]"), "_")
                               .replace(QRegularExpression("\\s+"), "_")
                               .trimmed();
        QString downloadsPath = "";
#ifdef Q_OS_ANDROID
        downloadsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
#else
        downloadsPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
#endif
        if (downloadsPath.isEmpty())
        {
            downloadsPath = QDir::homePath();
        }

        QDir dir(downloadsPath);
        if (!dir.exists())
        {
            dir.mkpath(".");
        }
        QString fullpath = downloadsPath + QDir::separator() + fileName;

        int counter = 1;
        QString base = fileName;
        while (QFile::exists(fullpath))
        {
            QString candidate = base;
            int dotPos = candidate.lastIndexOf(".");
            QString namePart = (dotPos > 0) ? candidate.left(dotPos) : candidate;
            QString extPart = (dotPos > 0) ? candidate.mid(dotPos) : "";
            candidate = QString("%1 (%2)%3").arg(namePart).arg(counter).arg(extPart);
            fullpath = dir.filePath(candidate);
            counter++;
        }
        return fullpath;
}

QString SchoolApp::headteacher_comment(const std::string &leve) const
{
        QString level = QString::fromStdString(leve);
        if (level == "EE1" || level == "A" || level == "A-")
        {
            return "Outstanding performance! Keep up the excellent work and continue to strive for greatness.";
        }
        else if (level == "EE2" || level == "B+")
        {
            return "Excellent performance! Your dedication sets a high standard, keep it up.";
        }
        else if (level == "ME1" || level == "B")
        {
            return "Very good performance! With a bit more effort, you can reach the next level.";
        }
        else if (level == "ME2" || level == "B-")
        {
            return "Good performance! Keep working hard and aim for even better results.";
        }
        else if (level == "AE1" || level == "C")
        {
            return "Satisfactory performance! Focus on improving in key areas to boost your overall performance.";
        }
        else if (level == "AE2" || level == "C-")
        {
            return "Fair performance! With consistent effort and focus, you can improve significantly.";
        }
        else if (level == "BE1" || level == "D+")
        {
            return "Needs improvement! Let's work together to identify areas of weakness and create a plan for improvement.";
        }
        else if (level == "BE2" || level == "D-")
        {
            return "Improvement is needed! It's important to seek help and put in extra effort to improve your understanding and skills.";
        }
        else if (level == "E")
        {
            return "Weak results. Work harder and seek teacher help.";
        }
        else if (level == "D")
        {
            return "Fair effort but results are low. Increase revision and complete homework.";
        }
        else if (level == "C+")
        {
            return "Fair performance. Aim higher with more revision. Keep working hard.";
        }
        else
        {
            return "";
        }
}
QString SchoolApp::teacher_comment(const std::string &lev) const
{
        QString level = QString::fromStdString(lev);
        if (level == "EE1" || level == "A" || level == "A-")
        {
            return "Outstanding performance! Your hard work and dedication are truly commendable. Keep up the excellent work!";
        }
        else if (level == "EE2" || level == "B+" || level == "B")
        {
            return "Excellent performance! Your commitment to learning is evident, keep the good work going!";
        }
        else if (level == "ME1" || level == "B-")
        {
            return "Very good performance! With a little more effort, you can reach the next level. Keep pushing yourself!";
        }
        else if (level == "ME2" || level == "C+" || level == "C")
        {
            return "Good performance! You're doing well, but there's room for improvement. Keep striving for better results.";
        }
        else if (level == "AE1" || level == "C-")
        {
            return "Satisfactory performance! Focus on improving in key areas to boost your overall performance. You have potential!";
        }
        else if (level == "AE2" || level == "D+")
        {
            return "Fair performance! With consistent effort and focus, you can improve significantly. Don't give up!";
        }
        else if (level == "BE1" || level == "D")
        {
            return "Needs improvement! Let's work together to identify areas of weakness and create a plan for improvement. You can do it!";
        }
        else if (level == "BE2" || level == "E" || level == "D-")
        {
            return "Improvement is needed! It's important to seek help and put in extra effort to improve your understanding and skills. Let's work on this together!";
        }
        else
        {
            return "";
        }
}
School::school SchoolApp::FetchSchoolDetails(const std::string &school_id)
{
        School::school details;
        try
        {
            std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
            details = client.GetSchoolDetails(school_id, user);
        }
        catch (const std::runtime_error &e)
        {
            auto msg = QString::fromStdString(e.what());
            if (msg.contains("failed to connect") || msg.contains("Connection timed out"))
            {
                QMessageBox::warning(this, "Network Error", "Failed to connect to the server. Please check your internet connection and try again.");
                Logout();
            }
            QMessageBox::warning(this, "Error", msg);
            Logout();
        }
        catch (const std::exception &e)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(e.what()));
            Logout();
        }
        catch (...)
        {
            QMessageBox::warning(this, "Error", "Unexpected error occurred while retrieving school details");
            Logout();
        }
        return details;
}
void SchoolApp::LoadSchools()
{
        if (currentUser.role != "DEVELOPER")
            return;

        std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
        try
        {
            std::vector<School::school> schools;
            auto list = client.GetAllSchools(currentUser.role.toStdString(), user, currentUser.school_id.toStdString());
            for (const auto &school : list.schools())
            {
                schools.push_back(school);
            }
            if (schools.empty())
            {
                QMessageBox::warning(this, "No schools", "No schools found for your account. Please contact the administrator.");
                return;
            }
            schoolmodel->setSchools(schools);
        }
        catch (const std::runtime_error &e)
        {
            auto msg = QString::fromStdString(e.what());
            if (msg.contains("failed to connect") || msg.contains("Connection timed out"))
            {
                QMessageBox::warning(this, "Network Error", "Failed to connect to the server. Please check your internet connection and try again.");
            }
            else if (msg.contains("No suitable servers found"))
            {
                QMessageBox::warning(this, "Server Error", "Unable to connect to the server. Please try again later.");
            }
            QMessageBox::warning(this, "Error", msg);
        }
        catch (const std::exception &e)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(e.what()));
        }
        catch (...)
        {
            QMessageBox::warning(this, "Error", "Unexpected error occurred while retrieving school information");
        }
}
std::vector<School::Invoice> SchoolApp::LoadInvoices()
{
        std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
        std::vector<School::Invoice> invoices;
        try
        {
            auto list = client.fetchInvoiceList(currentUser.school_id.toStdString(), user);
            for (const auto &inv : list.invoices())
            {
                invoices.push_back(inv);
            }
        }
        catch (const std::runtime_error &e)
        {
            auto msg = QString::fromStdString(e.what());
            if (msg.contains("failed to connect") || msg.contains("Connection timed out"))
            {
                QMessageBox::warning(this, "Network Error", "Failed to connect to the server. Please check your internet connection and try again.");
            }
            QMessageBox::warning(this, "Error", msg);
        }
        catch (const std::exception &e)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(e.what()));
        }
        catch (...)
        {
            QMessageBox::warning(this, "Error", "Unexpected error occurred while retrieving invoices");
        }
        return invoices;
}

void SchoolApp::generateInvoice(const Invoice &inv, const QString &filepath)
{
        QPdfWriter writer(filepath);
        writer.setPageSize(QPageSize(QPageSize::A4));
        writer.setPageMargins(QMarginsF(50, 50, 50, 50));

        QPainter painter(&writer);
        int y = 150;
        int x = 150;

        // Title
        painter.setFont(QFont("Arial", 18, QFont::Bold));
        painter.drawText(x, y, "INVOICE");
        painter.setFont(QFont("Arial", 10));

        y += 1000;
        // Invoice details
        painter.drawText(x, y, "Invoice No: " + inv.invoiceNumber);
        y += 300;

        painter.drawText(x, y, "Date: " + inv.date);
        y += 300;
        painter.drawText(x, y, "Due Date: " + inv.dueDate);
        y += 300;
        painter.drawText(x, y, "Billing Year: " + QString::number(inv.billingYear));
        y += 300;
        painter.drawText(x, y, "Status: " + inv.status);
        y += 350;
        // From
        painter.drawText(x, y, "From:");
        painter.drawText(x + 450, y, inv.fromName);
        y += 650;
        // To
        painter.drawText(x, y, "To:");
        // y += 300;
        painter.drawText(x + 250, y, inv.toName);
        y += 300;
        // Description
        painter.drawText(x, y, "Description:");

        QRect descriptionRect(x + 1000, y, 5000, 400);
        painter.drawText(descriptionRect, Qt::TextWordWrap, inv.description);

        y += descriptionRect.height() + 150;
        // Total
        painter.setFont(QFont("Arial", 12, QFont::Bold));
        painter.drawText(
            x, y, "Total: Ksh " + QString::number(inv.amount, 'f', 2));
        y += 400;
        // Payment details
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(x, y, "Payment Method:");
        y += 300;
        painter.drawText(x + 40, y, "M-Pesa (send/deposit)");
        y += 300;

        painter.drawText(x + 40, y, "Phone: " + inv.fromPhone);
        painter.drawText(x + 4, y + 300, "Account Name: Samwel Nyol");
        painter.end();
}
void SchoolApp::generateReceipt(const Receipt &re, const QString &filepath)
{
        QPdfWriter writer(filepath);
        writer.setPageSize(QPageSize(QPageSize::A4));
        writer.setPageMargins(QMarginsF(40, 40, 40, 40));

        QPainter painter(&writer);

        int y = 100;
        int x = 150;

        // Title
        painter.setFont(QFont("Arial", 18, QFont::Bold));
        painter.drawText(x, y, "RECEIPT");

        painter.setFont(QFont("Arial", 10));

        y += 300;

        // Receipt details
        painter.drawText(x, y, "Receipt No: " + re.receiptNumber);
        y += 300;

        painter.drawText(x, y, "Invoice No: " + re.invoiceNumber);
        y += 300;
        painter.drawText(x, y, "Date: " + re.date);
        y += 300;

        // Received from
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(x, y, "Received From:");
        painter.setFont(QFont("Arial", 11));
        painter.drawText(x + 1700, y, re.receivedFrom);
        y += 300;
        // Amount
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(x, y, "Amount: Ksh " + QString::number(re.amount, 'f', 2));
        y += 300;
        painter.drawText(x, y, "Amount in words: ");
        painter.drawText(QRect(x + 500, y, 4500, 200), Qt::TextWordWrap, re.amountInWords);
        y += 500;
        // Description
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(x, y, "Description: ");
        painter.setFont(QFont("Arial", 11));
        painter.drawText(QRect(x + 500, y, 4500, 300), Qt::TextWordWrap, re.description);
        // Payment details
        y += 450;
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(x, y, "Payment Details:");
        y += 300;
        painter.setFont(QFont("Arial", 11));
        painter.drawText(x + 40, y, "Method: " + re.paymentMethod);
        y += 300;
        painter.drawText(x + 40, y, "Transaction Code: " + re.transactionCode);
        y += 300;
        painter.drawText(x + 40, y, "Sender Name: " + re.senderName);
        y += 300;

        // Signature
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        painter.drawText(x, y, "Received By:");
        painter.setFont(QFont("Arial", 11));
        painter.drawText(x + 1200, y, "Samwel Nyol");
        painter.end();
}
void SchoolApp::GetLatestInvoice_Receipt()
{
        std::vector<School::Invoice> invoices = LoadInvoices();
        if (invoices.empty())
        {
            QMessageBox::information(this, "No Invoices", "No invoices found for this school.");
            return;
        }
        const School::Invoice &latestInvoice = invoices.back();

        latest_invoice.invoiceNumber = QString::fromStdString(latestInvoice.invoicenumber());
        latest_invoice.fromName = "Nyol Exam Management System";
        latest_invoice.fromPhone = "0702485062";
        latest_invoice.toName = school_details.name;

        QDateTime initdate = QDateTime::fromSecsSinceEpoch(latestInvoice.startdate().seconds(), Qt::UTC);
        initdate = initdate.toLocalTime();
        latest_invoice.date = initdate.toString("yyyy-MM-dd");

        QDateTime now = QDateTime::currentDateTime();
        QDateTime duedate = QDateTime::fromSecsSinceEpoch(latestInvoice.duedate().seconds(), Qt::UTC);
        duedate = duedate.toLocalTime();
        latest_invoice.dueDate = duedate.toString("yyyy-MM-dd");
        latest_invoice.timediff = now.secsTo(duedate);

        latest_invoice.amount = latestInvoice.amount();
        latest_invoice.description = QString::fromStdString(latestInvoice.description());
        latest_invoice.billingYear = latestInvoice.billingyear();
        latest_invoice.status = QString::fromStdString(School::InvoiceStatus_Name(latestInvoice.status()));

        if (latestInvoice.status() == School::InvoiceStatus::INVOICE_PAID)
        {

            QFuture<void> future = QtConcurrent::run([this]()
                                                     {
            try{
                std::string user = "Name: " + currentUser.teachername.toStdString() + " code:" + std::to_string(currentUser.teachercode);
                auto receiptlist=client.fetchReceiptList(currentUser.school_id.toStdString(), user);
                QMetaObject::invokeMethod(this,[this,receiptlist](){
                    for(const auto& rec:receiptlist.receipts())
                    {
                        if(rec.invoiceid() == latest_invoice.invoiceNumber.toStdString())
                        {
                            latest_receipt.receiptNumber = QString::fromStdString(rec.receiptnumber());
                            latest_receipt.invoiceNumber = QString::fromStdString(rec.invoiceid());
                            latest_receipt.amount = rec.amount();

                            QDateTime datetime=QDateTime::fromSecsSinceEpoch(rec.date().seconds(),Qt::UTC);
                            datetime=datetime.toLocalTime();
                            latest_receipt.date = datetime.toString("yyyy-MM-dd");
                            latest_receipt.description = QString::fromStdString(rec.description());

                            School::paymentDetails paydetails=rec.payment();
                            latest_receipt.receivedFrom = school_details.name;
                            latest_receipt.paymentMethod = QString::fromStdString(paydetails.method());
                            latest_receipt.transactionCode = QString::fromStdString(paydetails.transactioncode());
                            latest_receipt.senderName = QString::fromStdString(paydetails.sendername());
                            latest_receipt.amountInWords=QString::fromStdString(rec.amountinwords());
                            break;
                        }
                    }
                },Qt::QueuedConnection);
            }
            catch (const std::runtime_error &e)
            {
                QMetaObject::invokeMethod(this, [this, e=QString::fromStdString(e.what())]()
                                         { 
                    if(e.contains("failed to connect")||e.contains("Connection timed out")){
                        QMessageBox::warning(this, "Network Error", "Failed to connect to the server. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::warning(this, "Server Error", "Unable to connect to the server. Please try again later.");
                    }
                    QMessageBox::warning(this, "Error", e); 
                },Qt::QueuedConnection);
            }
            catch (const std::exception &e)
            {
                QMetaObject::invokeMethod(this, [this, e]()
                                         { QMessageBox::warning(this, "Error", QString::fromStdString(e.what())); },Qt::QueuedConnection);
            }
            catch (...)
            {
                QMetaObject::invokeMethod(this, [this]()
                { QMessageBox::warning(this, "Error", "Unexpected error occurred while confirming payment"); },Qt::QueuedConnection);
            } });
            QFutureWatcher<void> *watcher = new QFutureWatcher<void>();
            QPointer<QFutureWatcher<void>> watcherPtr(watcher);
            connect(watcher, &QFutureWatcher<void>::finished, this, [this, watcherPtr]()
                    {
                    if(!watcherPtr)return;
                    watcherPtr->deleteLater(); });
            watcher->setFuture(future);
        }
}
bool SchoolApp::isStatusActive()
{
        return (latest_invoice.status == "INVOICE_PAID" || latest_invoice.timediff > 0);
}
void SchoolApp::buildInvoicePage()
{
        invoicepage = new QWidget(this);
        invoicepage->setStyleSheet(setpagestyle());
        QVBoxLayout *vlayout = new QVBoxLayout(invoicepage);
        auto title = new QPlainTextEdit("Generate Invoice for schools here", invoicepage);
        title->setReadOnly(true);
        title->setMaximumHeight(55);

        if (schoolmodel->rowCount() <= 0)
            LoadSchools();

        auto *schoollabel = new QLabel("Select School:");
        auto *schoolcombo = new QComboBox();
        schoolcombo->setModel(schoolmodel);
        QHBoxLayout *schoolhbox = new QHBoxLayout();
        schoolhbox->addWidget(schoollabel);
        schoolhbox->addWidget(schoolcombo);
        schoolhbox->addStretch();

        auto *yearlabel = new QLabel("Select Year:", invoicepage);
        auto *yearcombo = new QComboBox(invoicepage);
        QHBoxLayout *yearhbox = new QHBoxLayout();
        yearhbox->addWidget(yearlabel);
        yearhbox->addWidget(yearcombo);
        yearhbox->addStretch();
        int startYear = 2026;
        int count = 5;
        for (int i = 0; i < count; ++i)
        {
            yearcombo->addItem(QString::number(startYear + i));
        }

        auto *amountlabel = new QLabel("Amount (Ksh):", invoicepage);
        auto *amountedit = new QLineEdit(invoicepage);
        QHBoxLayout *amounthbox = new QHBoxLayout();
        amounthbox->addWidget(amountlabel);
        amounthbox->addWidget(amountedit);
        amountedit->setValidator(new QDoubleValidator(0, 1000000, 2, this));
        amountedit->setPlaceholderText("Enter amount in Ksh");
        amountedit->setMaximumWidth(100);
        amounthbox->addStretch();

        auto *datelabel = new QLabel("Set time frame:");
        QDateEdit *fromDate = new QDateEdit(QDate::currentDate());
        QDateEdit *toDate = new QDateEdit(QDate::currentDate());
        fromDate->setCalendarPopup(true);
        toDate->setCalendarPopup(true);

        fromDate->setDisplayFormat("yyyy-MM-dd");
        fromDate->setStyleSheet("QDateEdit { background-color: white; color: black; }");
        toDate->setDisplayFormat("yyyy-MM-dd");
        toDate->setStyleSheet("QDateEdit { background-color: white; color: black; }");
        QHBoxLayout *datehbox = new QHBoxLayout();
        datehbox->addWidget(datelabel);
        datehbox->addWidget(new QLabel("From "));
        datehbox->addWidget(fromDate);
        datehbox->addWidget(new QLabel("To: "));
        datehbox->addWidget(toDate);
        datehbox->addStretch();

        QPushButton *invoicebtn = new QPushButton("Send Invoice");
        QPushButton *backbtn = new QPushButton("back");
        auto btnhbox = new QHBoxLayout();
        btnhbox->addWidget(invoicebtn);
        btnhbox->addWidget(backbtn);

        vlayout->addWidget(title);
        vlayout->addLayout(schoolhbox);
        vlayout->addLayout(yearhbox);
        vlayout->addLayout(amounthbox);
        vlayout->addLayout(datehbox);
        vlayout->addLayout(btnhbox);

        connect(backbtn, &QPushButton::clicked, this, [this]()
                { stack->setCurrentWidget(developerpage); });
        connect(invoicebtn, &QPushButton::clicked, this, [this, schoolcombo, yearcombo, amountedit, fromDate, toDate]()
                {
                QString school = schoolcombo->currentText();
                QString year = yearcombo->currentText();
                QString amountStr = amountedit->text().trimmed();
                QDate from = fromDate->date();
                QDate to = toDate->date();

                bool ok;
                double amount = amountStr.toDouble(&ok);

                if (school.isEmpty() || year.isEmpty())
                {
                    QMessageBox::warning(this, "Input Error", "Please fill in the school and year fields!");
                    return;
                }

                if (!ok || amount <= 0)
                {
                    QMessageBox::warning(this, "Input Error", "Invalid amount!");
                    return;
                }

                if (from > to)
                {
                    QMessageBox::warning(this, "Input Error", "From date cannot be after To date!");
                    return;
                }
                School::Invoice inv;
                QString invoiceNum = "INV-" + QString::number(QDateTime::currentMSecsSinceEpoch());
                inv.set_invoicenumber(invoiceNum.toStdString());

                QDateTime fromDateTime(from, QTime(0, 0), Qt::UTC);
                google::protobuf::Timestamp startTs;
                startTs.set_seconds(fromDateTime.toSecsSinceEpoch());
                startTs.set_nanos(0);
                *inv.mutable_startdate() = startTs;

                QDateTime toDateTime(to, QTime(23, 59, 59), Qt::UTC);
                google::protobuf::Timestamp dueTs;
                dueTs.set_seconds(toDateTime.toSecsSinceEpoch());
                dueTs.set_nanos(0);
                *inv.mutable_duedate() = dueTs;

                inv.set_amount(amount);
                inv.set_description("Invoice for Nyol Assessment manager subscription for the year " + year.toStdString());
                inv.set_schoolid(school.toStdString());
                inv.set_billingyear(year.toInt());

                QString filepath = reportpdfpath(invoiceNum + ".pdf");
                QFuture<void> future = QtConcurrent::run([this, inv]()
                                                         {
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                auto response=client.AddInvoice(inv,user);
                QMetaObject::invokeMethod(this,[this,response](){
                    QMessageBox::information(this,"Success",QString::fromStdString(response));
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("failed to connect")||e.contains("Connection timed out")){
                        QMessageBox::warning(this, "Network Error", "Failed to connect to the server. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::warning(this, "Server Error", "Unable to connect to the server. Please try again later.");
                    }
                    QMessageBox::warning(this,"Error",e);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e](){
                    QMessageBox::warning(this,"Error",QString::fromStdString(e.what()));
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::warning(this,"Error","Unexpected error occurred while generating invoice PDF");
                },Qt::QueuedConnection);
            } });
                QFutureWatcher<void> *watcher = new QFutureWatcher<void>(this);
                QPointer<QFutureWatcher<void>> safeWatcher(watcher);
                connect(watcher, &QFutureWatcher<void>::finished, this, [this, safeWatcher, yearcombo, schoolcombo, amountedit, fromDate, toDate]()
                        {
            if(!safeWatcher)return;
                yearcombo->clear();
                 int startYear=2026;
                int count=5;
                for(int i=0;i<count;++i){
                    yearcombo->addItem(QString::number(startYear+i));
                }
                schoolcombo->setCurrentIndex(0);
                amountedit->clear();
                fromDate->setDate(QDate::currentDate());
                toDate->setDate(QDate::currentDate());
            safeWatcher->deleteLater(); });
                watcher->setFuture(future); });
}
void SchoolApp::buildReceiptPage()
{
        receiptpage = new QWidget(this);
        receiptpage->setStyleSheet(setpagestyle());
        QVBoxLayout *vlayout = new QVBoxLayout(receiptpage);
        auto title = new QPlainTextEdit("Generate Receipt for schools here", receiptpage);
        title->setReadOnly(true);
        title->setMaximumHeight(55);
        if (schoolmodel->rowCount() <= 0)
            LoadSchools();

        auto *schoollabel = new QLabel("Select School:", receiptpage);
        auto *schoolcombo = new QComboBox(receiptpage);
        schoolcombo->setModel(schoolmodel);
        QHBoxLayout *schoolhbox = new QHBoxLayout();
        schoolhbox->addWidget(schoollabel);
        schoolhbox->addWidget(schoolcombo);

        auto *invoicelabel = new QLabel("Select Invoice:");
        auto *invoicecombo = new QComboBox();
        invoicecombo->setMaximumWidth(200);
        QHBoxLayout *invoicehbox = new QHBoxLayout();
        invoicehbox->addWidget(invoicelabel);
        invoicehbox->addWidget(invoicecombo);
        invoicehbox->addStretch();

        connect(schoolcombo, &QComboBox::currentTextChanged, this, [this, invoicecombo, schoolcombo]()
                {
        auto text=schoolcombo->currentText();
        invoicecombo->clear();
        QFuture<void>future=QtConcurrent::run([this,invoicecombo,text](){
            std::string user="";
            try{
                auto invoices =client.fetchInvoiceList(text.toStdString(),user);
                QMetaObject::invokeMethod(this,[this,invoices,invoicecombo](){
                    if(invoices.invoices().empty()){
                        invoicecombo->addItem("--No invoices--");
                    }else{
                        invoicecombo->addItem("--select--");
                        for(const auto& inv:invoices.invoices()){
                            invoicecombo->addItem(QString::fromStdString(inv.invoicenumber()));
                        }
                    }
                },Qt::QueuedConnection);

            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("failed to connect")||e.contains("Connection timed out")){
                        QMessageBox::warning(this, "Network Error", "Failed to connect to the server. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::warning(this, "Server Error", "Unable to connect to the server. Please try again later.");
                    }
                    QMessageBox::warning(this,"Error",e);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e](){
                    QMessageBox::warning(this,"Error",QString::fromStdString(e.what()));
                },Qt::QueuedConnection);
            }
             catch(...){
                QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::warning(this,"Error","Unexpected error occured!");
                },Qt::QueuedConnection);
            }
            
        });
        QFutureWatcher<void>*watcher=new QFutureWatcher<void>();
        QPointer<QFutureWatcher<void>>safewatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,safewatcher](){
            if(!safewatcher)return;
            safewatcher->deleteLater();
        });
        watcher->setFuture(future); });

        auto *paymentdetails = new QPlainTextEdit("Enter payment details here...");
        paymentdetails->setReadOnly(true);
        paymentdetails->setMaximumHeight(55);

        auto *methodlabel = new QLabel("Payment Method:");
        auto *methodcombo = new QComboBox();
        methodcombo->addItems({"--select--", "M-Pesa", "Bank Transfer", "Cash"});
        QHBoxLayout *methodhbox = new QHBoxLayout();
        methodhbox->addWidget(methodlabel);
        methodhbox->addWidget(methodcombo);
        methodhbox->addStretch();

        auto *transactionlabel = new QLabel("Transaction Code:");
        auto *transactionedit = new QLineEdit();
        auto *transactionhbox = new QHBoxLayout();
        transactionhbox->addWidget(transactionlabel);
        transactionhbox->addWidget(transactionedit);
        transactionedit->setPlaceholderText("Enter M-Pesa code or bank transaction ID");
        transactionhbox->addStretch();

        auto *senderlabel = new QLabel("Sender Name:");
        auto *senderedit = new QLineEdit();
        senderedit->setPlaceholderText("Enter sender name");
        auto *senderhbox = new QHBoxLayout();
        senderhbox->addWidget(senderlabel);
        senderhbox->addWidget(senderedit);
        senderhbox->addStretch();

        auto *amountlabel = new QLabel("Amount (Ksh): ");
        auto *amountedit = new QLineEdit();
        auto *amounthbox = new QHBoxLayout();
        amounthbox->addWidget(amountlabel);
        amounthbox->addWidget(amountedit);
        amountedit->setValidator(new QDoubleValidator(0, 1000000, 2, this));
        amountedit->setPlaceholderText("Enter amount in Ksh");
        amounthbox->addStretch();

        auto *amountinwordslabel = new QLabel("Amount in words:");
        auto *amountinwordsedit = new QLineEdit();
        amountinwordsedit->setPlaceholderText("Enter amount in words");
        amountinwordsedit->setMaximumWidth(300);
        auto *amountinwordshbox = new QHBoxLayout();
        amountinwordshbox->addWidget(amountinwordslabel);
        amountinwordshbox->addWidget(amountinwordsedit);
        amountinwordshbox->addStretch();

        QPushButton *receiptbtn = new QPushButton("Send Receipt");
        QPushButton *backbtn = new QPushButton("Back");
        auto btnhbox = new QHBoxLayout();
        btnhbox->addWidget(receiptbtn);
        btnhbox->addWidget(backbtn);

        vlayout->addWidget(title);
        vlayout->addLayout(schoolhbox);
        vlayout->addLayout(invoicehbox);
        vlayout->addWidget(paymentdetails);
        vlayout->addLayout(methodhbox);
        vlayout->addLayout(transactionhbox);
        vlayout->addLayout(senderhbox);
        vlayout->addLayout(amounthbox);
        vlayout->addLayout(amountinwordshbox);
        vlayout->addLayout(btnhbox);

        connect(backbtn, &QPushButton::clicked, this, [this, schoolcombo, invoicecombo, amountedit]()
                {
        stack->setCurrentWidget(developerpage);
        if(schoolcombo) schoolcombo->setCurrentIndex(0);
        if(invoicecombo) invoicecombo->clear();
        if(amountedit) amountedit->clear(); });
        connect(receiptbtn, &QPushButton::clicked, this, [this, amountinwordsedit, schoolcombo, invoicecombo, methodcombo, transactionedit, senderedit, amountedit]()
                {
                QString school = schoolcombo->currentText();
                QString invoice = invoicecombo->currentText();
                QString method = methodcombo->currentText();
                QString transactionCode = transactionedit->text().trimmed();
                QString senderName = senderedit->text().trimmed();
                QString amountStr = amountedit->text().trimmed();
                QString amountInWords = amountinwordsedit->text().trimmed();

                bool ok;
                double amount = amountStr.toDouble(&ok);

                if (school.isEmpty() || invoice.isEmpty())
                {
                    QMessageBox::warning(this, "Input Error", "Please select a school and invoice!");
                    return;
                }
                if(amountInWords.isEmpty())
                {
                    QMessageBox::warning(this, "Input Error", "Please enter the amount in words!");
                    return;
                }
                if (method == "--select--")
                {
                    QMessageBox::warning(this, "Input Error", "Please select a payment method!");
                    return;
                }
                if (!ok || amount <= 0)
                {
                    QMessageBox::warning(this, "Input Error", "Invalid amount!");
                    return;
                }
                if (method.contains("M-Pesa") || method.contains("Bank Transfer"))
                {
                    if (transactionCode.isEmpty())
                    {
                        QMessageBox::warning(this, "Input Error", "Please enter the transaction code!");
                        return;
                    }
                }
                if ((method.contains("M-Pesa") || method.contains("Bank Transfer")) && senderName.isEmpty())
                {
                    QMessageBox::warning(this, "Input Error", "Please enter the sender name!");
                    return;
                }
                School::Receipt re;
                QString receiptNum = "REC-" + QString::number(QDateTime::currentMSecsSinceEpoch());
                re.set_receiptnumber(receiptNum.toStdString());
                re.set_schoolid(school.toStdString());
                re.set_invoiceid(invoice.toStdString());
                re.set_amountinwords(amountInWords.toStdString());
                google::protobuf::Timestamp now;
                now.set_seconds(QDateTime::currentSecsSinceEpoch());
                now.set_nanos(0);
                *re.mutable_date() = now;
                School::paymentDetails *pd = re.mutable_payment();
                pd->set_method(method.toStdString());
                pd->set_transactioncode(transactionCode.toStdString());
                pd->set_sendername(senderName.toStdString());
                re.set_amount(amount);
                re.set_description("Payment for invoice " + invoice.toStdString());

                QFuture<void> future = QtConcurrent::run([this, re](){
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                auto response=client.AddReceipt(re,user);
                QMetaObject::invokeMethod(this,[this,response](){
                    QMessageBox::information(this,"Success",QString::fromStdString(response));
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what())](){
                    if(e.contains("failed to connect")||e.contains("Connection timed out")){
                        QMessageBox::warning(this, "Network Error", "Failed to connect to the server. Please check your internet connection and try again.");
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::warning(this, "Server Error", "Unable to connect to the server. Please try again later.");
                    }
                    QMessageBox::warning(this,"Error",e);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e](){
                    QMessageBox::warning(this,"Error",QString::fromStdString(e.what()));
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this](){
                    QMessageBox::warning(this,"Error","Unexpected error occurred sending receipt details to server");
                },Qt::QueuedConnection); 
            } });
                QFutureWatcher<void> *watcher = new QFutureWatcher<void>(this);
                QPointer<QFutureWatcher<void>> safeWatcher(watcher);
                connect(watcher,&QFutureWatcher<void>::finished,this,[this,safeWatcher,amountinwordsedit,schoolcombo,invoicecombo,methodcombo,transactionedit,senderedit, amountedit]()
                        {
            if(!safeWatcher)return;
                schoolcombo->setCurrentIndex(0);
                invoicecombo->setCurrentIndex(0);
                methodcombo->setCurrentIndex(0);
                transactionedit->clear();
                senderedit->clear();
                amountedit->clear();
                amountinwordsedit->clear();
                safeWatcher->deleteLater();});
                watcher->setFuture(future); });
}
void SchoolApp::buildschoolpage()
{
        schoolpage = new QWidget();
        schoolpage->setStyleSheet(setpagestyle());
        QVBoxLayout *vlayout = new QVBoxLayout(schoolpage);
        auto title = new QPlainTextEdit("School Details", schoolpage);
        title->setReadOnly(true);
        title->setMaximumHeight(55);

        auto *schoolname = new QLabel("School Name: ");
        auto *editcheckbox = new QCheckBox("Enable Edit");
        auto *nameinput = new QLineEdit();
        nameinput->setText(school_details.name);
        nameinput->setReadOnly(true);
        QHBoxLayout *namehbox = new QHBoxLayout();
        namehbox->addWidget(schoolname);
        namehbox->addWidget(nameinput);
        namehbox->addWidget(editcheckbox);
        namehbox->addStretch();

        if (isAdmin())
        {
        }
        else
        {
            editcheckbox->hide();
        }

        auto *addresslabel = new QLabel("School Address: ");
        auto *addressinput = new QLineEdit();
        addressinput->setText(school_details.address);
        addressinput->setReadOnly(true);
        QHBoxLayout *addresshbox = new QHBoxLayout();
        addresshbox->addWidget(addresslabel);
        addresshbox->addWidget(addressinput);
        addresshbox->addStretch();

        auto *emailabel = new QLabel("School Email: ");
        auto *emailinput = new QLineEdit();
        emailinput->setText(school_details.email);
        emailinput->setReadOnly(true);
        QHBoxLayout *emailhbox = new QHBoxLayout();
        emailhbox->addWidget(emailabel);
        emailhbox->addWidget(emailinput);
        emailhbox->addStretch();

        auto *mottolabel = new QLabel("School Motto: ");
        auto *mottoinput = new QLineEdit();
        mottoinput->setText(school_details.motto);
        mottoinput->setReadOnly(true);
        QHBoxLayout *mottobox = new QHBoxLayout();
        mottobox->addWidget(mottolabel);
        mottobox->addWidget(mottoinput);
        mottobox->addStretch();

        QLabel *SchoolHeadLabel = new QLabel("School Head (HOI): ");
        QLineEdit *schoolheadinput = new QLineEdit();
        schoolheadinput->setText(school_details.school_head);
        schoolheadinput->setReadOnly(true);
        QHBoxLayout *schoolheadhbox = new QHBoxLayout();
        schoolheadhbox->addWidget(SchoolHeadLabel);
        schoolheadhbox->addWidget(schoolheadinput);
        schoolheadhbox->addStretch();

        auto *setheadlabel = new QLabel("Set School Head(HOI): ");
        auto *headcombo = new QComboBox();
        if (teachermodel->rowCount() <= 0)
            LoadTeachers();
        headcombo->setModel(teachermodel);
        auto *setschoolheadbtn = new QPushButton("add");
        QHBoxLayout *setschoolheadhbox = new QHBoxLayout();
        setschoolheadhbox->addWidget(setheadlabel);
        setschoolheadhbox->addWidget(headcombo);
        setschoolheadhbox->addWidget(setschoolheadbtn);
        setschoolheadhbox->addStretch();

        auto *removeheadlabel = new QLabel("Remove Current School Head(HOI): ");
        auto *removeheadbtn = new QPushButton("Remove");
        QHBoxLayout *removeheadhbox = new QHBoxLayout();
        removeheadhbox->addWidget(removeheadlabel);
        removeheadhbox->addWidget(removeheadbtn);
        removeheadhbox->addStretch();

        auto *savebtn = new QPushButton("Save Changes");
        auto *backbtn = new QPushButton("Back");
        QHBoxLayout *btnhbox = new QHBoxLayout();
        btnhbox->addWidget(savebtn);
        btnhbox->addWidget(backbtn);

        vlayout->addWidget(title);
        vlayout->addLayout(namehbox);
        vlayout->addLayout(addresshbox);
        vlayout->addLayout(emailhbox);
        vlayout->addLayout(mottobox);
        vlayout->addLayout(schoolheadhbox);
        vlayout->addLayout(setschoolheadhbox);
        vlayout->addLayout(removeheadhbox);
        vlayout->addLayout(btnhbox);

        auto *bilingstatus = new QPlainTextEdit("Subscription Status: ");
        bilingstatus->setReadOnly(true);
        bilingstatus->setMaximumHeight(55);
        vlayout->addWidget(bilingstatus);

        auto *statuslabel = new QLabel("Status: ");
        auto *statusvalue = new QLineEdit();
        statusvalue->setText(school_details.subscription_status);
        statusvalue->setReadOnly(true);
        QHBoxLayout *statushbox = new QHBoxLayout();
        statushbox->addWidget(statuslabel);
        statushbox->addWidget(statusvalue);
        statushbox->addStretch();
        vlayout->addLayout(statushbox);

        auto *invoicelabel = new QLabel("download invoice:");
        auto *invoicebtn = new QPushButton("download");
        QHBoxLayout *invoicehbox = new QHBoxLayout();
        invoicehbox->addWidget(invoicelabel);
        invoicehbox->addWidget(invoicebtn);
        invoicehbox->addStretch();

        auto *receiplabel = new QLabel("download receipt:");
        auto *receiptbtn = new QPushButton("download");
        QHBoxLayout *receipthbox = new QHBoxLayout();
        receipthbox->addWidget(receiplabel);
        receipthbox->addWidget(receiptbtn);
        receipthbox->addStretch();

        vlayout->addLayout(invoicehbox);
        vlayout->addLayout(receipthbox);
        vlayout->addStretch();

        if (!isAdmin())
        {
            savebtn->hide();
            receiplabel->hide();
            receiptbtn->hide();
            invoicelabel->hide();
            invoicebtn->hide();
            statuslabel->hide();
            statusvalue->hide();
            bilingstatus->hide();
            setheadlabel->hide();
            headcombo->hide();
            setschoolheadbtn->hide();
            removeheadbtn->hide();
            removeheadlabel->hide();
        }
        // setting edit if toggle it enable editing of school details and if not it will be read only. only admin can edit school details
        connect(editcheckbox, &QCheckBox::toggled, this, [this, editcheckbox, nameinput, emailinput, mottoinput, savebtn](bool checked)
                {
        if(!isAdmin()){
            QMessageBox::warning(this,"Permission Denied","Only school administrators can edit school details!");
            editcheckbox->setChecked(false);
            return;
        }
        if(checked){
            //also set the background color to white to indicate it's editable
            nameinput->setReadOnly(false);
            nameinput->setStyleSheet("background-color: white; color: black;border:1px solid green;");
             emailinput->setStyleSheet("background-color: white; color: black;border:1px solid green;");
              mottoinput->setStyleSheet("background-color: white; color: black;border:1px solid green;");
            emailinput->setReadOnly(false);
            mottoinput->setReadOnly(false);
            savebtn->setEnabled(true);

        }else{
            nameinput->setStyleSheet("background-color: #ffffff; color: #1f2937; border: 1px solid #cfd8dc;");
            emailinput->setStyleSheet("background-color: #ffffff; color: #1f2937; border: 1px solid #cfd8dc;");
            mottoinput->setStyleSheet("background-color: #ffffff; color: #1f2937; border: 1px solid #cfd8dc;");
            nameinput->setReadOnly(true);
            emailinput->setReadOnly(true);
            mottoinput->setReadOnly(true);
            savebtn->setEnabled(false);
        } });
        connect(setschoolheadbtn, &QPushButton::clicked, this, [=, this]
                {
        if(!isAdmin()){
            QMessageBox::warning(this,"Permission Denied","Only school administrators can set the school head!");
            return;
        }
        headcombo->setEnabled(false);
        setschoolheadbtn->setEnabled(false);
        removeheadbtn->setEnabled(false);
        auto index=headcombo->currentIndex();
        if(index<0){
            QMessageBox::warning(this,"Input Error","Please select a teacher to set as school head!");
            headcombo->setEnabled(true);
            setschoolheadbtn->setEnabled(true);
            removeheadbtn->setEnabled(true);
            return;
        }
        School::Teacher selectedTeacher=teachermodel->getTeacherAt(index);
        QString teacherName=QString::fromStdString(selectedTeacher.name());

        [[maybe_unused]] QFuture<void>future=QtConcurrent::run([=,this]{
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                School::AddSchoolHeadRequest request;
                request.set_schoolid(school_details.School_id.toStdString());
                School::Teacher* teacher=request.mutable_teacher();
                teacher->CopyFrom(selectedTeacher);
                int code=teacher->code();

                auto response=client.Add_SchoolHead(request,user);
                QMetaObject::invokeMethod(this,[=,this](){
                    QMessageBox::information(this,"Success",QString::fromStdString(response));
                    schoolheadinput->setText(teacherName);

                    UpdateAdminStatus(code,false);
                    headcombo->setEnabled(true);
                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[=,this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::warning(this,"Network Error","Connection failed! Please check your internet connection and try again.");   
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::warning(this,"Server Unavailable","The server is currently unavailable. Please try again later.");
                    }else{
                        QMessageBox::warning(this,"Error",e);
                    }
                    headcombo->setEnabled(true);
                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[=,this,e=QString::fromStdString(e.what())](){
                    QMessageBox::warning(this,"Error",e);
                    headcombo->setEnabled(true);
                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);
             }
             catch(...){
                QMetaObject::invokeMethod(this,[=,this](){
                    QMessageBox::warning(this,"Error","Unexpected error occurred while setting school head");
                    headcombo->setEnabled(true);
                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);
             }
        }); });
        connect(removeheadbtn, &QPushButton::clicked, this, [=, this]()
                {
        if(!isAdmin()){
            QMessageBox::warning(this,"Permission Denied","Only school administrators can remove the school head!");
            return;
        }
        setschoolheadbtn->setEnabled(false);
        removeheadbtn->setEnabled(false);
        if(schoolheadinput->text().isEmpty()){
            QMessageBox::warning(this,"Input Error","No school head is currently set.");
            return;
        }
        QMessageBox::StandardButton reply=QMessageBox::question(this,"Confirm","Are you sure you want to remove the current school head?",QMessageBox::Yes|QMessageBox::No);
        if(reply==QMessageBox::No){
            setschoolheadbtn->setEnabled(false);
            removeheadbtn->setEnabled(false);
            return;
        }

        [[maybe_unused]] QFuture<void>future=QtConcurrent::run([=,this]{
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
                std::string schoolid=school_details.School_id.toStdString();

                auto response=client.Delete_SchoolHead(schoolid,user);
                QMetaObject::invokeMethod(this,[=,this](){
                    QMessageBox::information(this,"Success",QString::fromStdString(response));
                    schoolheadinput->clear();

                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);    
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[=,this,e=QString::fromStdString(e.what())](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::warning(this,"Network Error","Connection failed! Please check your internet connection and try again.");   
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::warning(this,"Server Unavailable","The server is currently unavailable. Please try again later.");
                    }else{
                        QMessageBox::warning(this,"Error",e);
                    }
                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[=,this,e=QString::fromStdString(e.what())](){
                    QMessageBox::warning(this,"Error",e);
                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);
             }
             catch(...){
                QMetaObject::invokeMethod(this,[=,this](){
                    QMessageBox::warning(this,"Error","Unexpected error occurred while removing school head");
                    setschoolheadbtn->setEnabled(true);
                    removeheadbtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
        }); });
        connect(invoicebtn, &QPushButton::clicked, this, [this, invoicebtn, receiptbtn, backbtn, savebtn]()
                {
        invoicebtn->setEnabled(false);
        receiptbtn->setEnabled(false);
        backbtn->setEnabled(false);
        savebtn->setEnabled(false);
        if(latest_invoice.invoiceNumber.isEmpty()){
            QMessageBox::information(this,"No Invoices","No invoices found for this school for the current period.");
            invoicebtn->setEnabled(true);
            receiptbtn->setEnabled(true);
            backbtn->setEnabled(true);
            savebtn->setEnabled(true);
            return;
        }
        if(latest_invoice.status=="INVOICE_PAID"){
            QMessageBox::information(this,"Invoice Paid","The latest invoice has already been paid. You can download the receipt instead.");
            invoicebtn->setEnabled(true);
            receiptbtn->setEnabled(true);
            backbtn->setEnabled(true);
            savebtn->setEnabled(true);
            return;
        }
        QString filepath=reportpdfpath(latest_invoice.invoiceNumber+".pdf");
        generateInvoice(latest_invoice,filepath);
        //QDesktopServices::openUrl(QUrl::fromLocalFile(filepath));
        invoicebtn->setEnabled(true);
        receiptbtn->setEnabled(true);
        backbtn->setEnabled(true);
        savebtn->setEnabled(true); 

        QMessageBox::information(this,"Invoice Generated","The invoice has been generated and saved to "+filepath); });
        connect(receiptbtn, &QPushButton::clicked, this, [this, receiptbtn, invoicebtn, backbtn, savebtn]()
                {
        receiptbtn->setEnabled(false);
        invoicebtn->setEnabled(false);
        backbtn->setEnabled(false);
        savebtn->setEnabled(false);
        if(latest_invoice.status!="INVOICE_PAID"){
            QMessageBox::information(this,"Invoice Not Paid","The latest invoice has not been paid yet. Please download the invoice and make payment to access the receipt.");
            receiptbtn->setEnabled(true);
            invoicebtn->setEnabled(true);
            backbtn->setEnabled(true);
            savebtn->setEnabled(true);
            return;
        }
        if(latest_receipt.receiptNumber.isEmpty()){
            QMessageBox::information(this,"No Receipts","No receipts found for the latest invoice.");
            receiptbtn->setEnabled(true);
            invoicebtn->setEnabled(true);
            backbtn->setEnabled(true);
            savebtn->setEnabled(true);
            return;
        }
        QString filepath=reportpdfpath(latest_receipt.receiptNumber+".pdf");
        generateReceipt(latest_receipt,filepath);
        receiptbtn->setEnabled(true);
        invoicebtn->setEnabled(true);
        backbtn->setEnabled(true);
        savebtn->setEnabled(true); 
        QMessageBox::information(this,"Receipt Generated","The receipt has been generated and saved to "+filepath); });

        connect(backbtn, &QPushButton::clicked, this, [this, statusvalue, nameinput, addressinput, emailinput, mottoinput]()
                { stack->setCurrentWidget(homepage); });
        connect(savebtn, &QPushButton::clicked, this, [this, editcheckbox, nameinput, addressinput, emailinput, mottoinput, savebtn, backbtn, receiptbtn, invoicebtn]()
                {
        backbtn->setEnabled(false);
        savebtn->setEnabled(false);
        receiptbtn->setEnabled(false);
        invoicebtn->setEnabled(false);
        QString name=nameinput->text().trimmed();
        QString address=addressinput->text().trimmed();
        QString email=emailinput->text().trimmed();
        QString motto=mottoinput->text().trimmed();

        QFuture<void>future=QtConcurrent::run([=,this](){
            try{
                std::string user="Name: "+currentUser.teachername.toStdString()+" code:"+std::to_string(currentUser.teachercode);
               
                School::UpdateSchoolRequest request;
                request.set_school_id(school_details.School_id.toStdString());
                request.set_school_name(name.toStdString());
                request.set_school_motto(motto.toStdString());
                request.set_school_email(email.toStdString());
                School::Role rol=isAdmin() ? School::ADMIN : School::TEACHER;
                request.set_role(rol);

                auto response=client.UpdateSchoolDetails(request,user);
                    QMetaObject::invokeMethod(this,[=,this](){
                        QMessageBox::information(this,"Success",QString::fromStdString(response));
                        mottoinput->setText(motto);
                        emailinput->setText(email);
                        nameinput->setText(name);
                        editcheckbox->setChecked(false);
                    },Qt::QueuedConnection);
            }
            catch(const std::runtime_error& e){
                QMetaObject::invokeMethod(this,[this,e=QString::fromStdString(e.what()),savebtn,backbtn,receiptbtn,invoicebtn](){
                    if(e.contains("Connection timed out")||e.contains("failed to connect")){
                        QMessageBox::warning(this,"Network Error","Connection failed! Please check your internet connection and try again.");   
                    }else if(e.contains("No suitable servers found")){
                        QMessageBox::warning(this,"Server Unavailable","The server is currently unavailable. Please try again later.");
                    }else{
                    QMessageBox::warning(this,"Error",e);
                    }
                    savebtn->setEnabled(true);
                    backbtn->setEnabled(true);
                    receiptbtn->setEnabled(true);
                    invoicebtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
            catch(const std::exception& e){
                QMetaObject::invokeMethod(this,[this,e,savebtn,backbtn,receiptbtn,invoicebtn](){
                    QMessageBox::warning(this,"Error",QString::fromStdString(e.what()));
                    savebtn->setEnabled(true);
                    backbtn->setEnabled(true);
                    receiptbtn->setEnabled(true);
                    invoicebtn->setEnabled(true);
                },Qt::QueuedConnection);
            }
            catch(...){
                QMetaObject::invokeMethod(this,[this,savebtn,backbtn,receiptbtn,invoicebtn](){
                    QMessageBox::warning(this,"Error","Unexpected error occurred while saving school details");
                    savebtn->setEnabled(true);
                    backbtn->setEnabled(true);
                    receiptbtn->setEnabled(true);
                    invoicebtn->setEnabled(true);
                },Qt::QueuedConnection); 
            } });
        QFutureWatcher<void>* watcher=new QFutureWatcher<void>(this);
        QPointer<QFutureWatcher<void>> safeWatcher(watcher);
        connect(watcher,&QFutureWatcher<void>::finished,this,[this,savebtn,backbtn,receiptbtn,invoicebtn,safeWatcher](){
            if(!safeWatcher)return;
            savebtn->setEnabled(true);
            backbtn->setEnabled(true);
            receiptbtn->setEnabled(true);
            invoicebtn->setEnabled(true);
            safeWatcher->deleteLater();
        });
        watcher->setFuture(future); });
}

int main(int argc, char *argv[])
{
        QApplication app(argc, argv);
        app.setWindowIcon(QIcon(":/assets/appicon.png"));

        SchoolApp manage;
        manage.adaptiveScreenSize();
        manage.show();
        return app.exec();
}