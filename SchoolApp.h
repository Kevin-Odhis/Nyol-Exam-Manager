#pragma once
#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QTableWidget>
#include <QLineEdit>
#include <memory>
#include <cctype>
#include "SubjectBreakdown.h"
#include <QPainter>
#include <QPdfWriter>
#include <QPageSize>
#include "UserContext.h"
#include <QLabel>
#include <QMessageBox>
#include "SchoolClient.h"
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QComboBox>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>
#include <QPointer>
#include <QtConcurrent/QtConcurrentRun>
#include <QFont>
#include <QListWidget>
#include <QListWidgetItem>
#include <QIntValidator>
#include <QDate>
#include <QColor>
#include <QFutureWatcher>
#include <QScroller>
#include "ScoreRow.h"
#include "TeacherModel.h"
#include "GradeModel.h"
#include "MeritListModel.h"
#include "ExamListModel.h"
#include "SubjectModel.h"
#include <QStandardItemModel>
#include <QStandardPaths>
#include <QDir>
#include <QCheckBox>
#include "StudentModel.h"
#include "UserSchool.h"
#include "ExportMerit.h"
#include "xlsxdocument.h"
#include "Billing.h"
#include "SchoolModel.h"
#include <QButtonGroup>
#include <functional>
#include "TermDate.h"

class SchoolApp : public QMainWindow
{
    Q_OBJECT
public:
    explicit SchoolApp(QWidget *parent = nullptr);
    ~SchoolApp();
    // helper functions
    bool isAdmin();
    void LoadTeachers();
    void PopulateMyGradesPage();
    void UpdateAdminStatus(int code, bool makeAdmin);
    QString headteacher_comment(const std::string &leve) const;
    QString teacher_comment(const std::string &lev) const;
    void exporttoExcel(MeritListModel *model, const QString &filename);
    QString resolveSavePath(const QString &filename);
    void LoadGrades();
    void HideAnallysisWidgets();
    void LoadStudents();
    void LoadExams();
    void generateInvoice(const Invoice &inv, const QString &filepath);
    void generateReceipt(const Receipt &re, const QString &filepath);
    School::school FetchSchoolDetails(const std::string &school_id);
    void ResetPassword();
    void Logout();
    void AddSubjectsToStudent(const std::vector<std::string> &subjects, const std::string &upi, const std::string &school_id);
    QString reportpdfpath(const QString &filename);
    void updateusername(QLineEdit *usernameinput);
    bool isallsubjectsLoaded(const std::string &grade, const std::string &exam);
    void setloadedSubject(const std::string &grade, const std::string &exam, const std::string &subject,
                          bool full_paper, int papa_number);
    void LoadStudentsScores(const std::string &grade, const std::string &exam, MeritListModel *model, bool full_paper,
                            const std::function<void(bool)> &finished,std::vector<School::exam_weight>exams={});
    void GradePerformance(const std::string &grade, const std::string &exam);
    void Analysis();
    void LoadSchools();
    bool isStatusActive();
    std::vector<School::Invoice> LoadInvoices();
    QString setpagestyle();
    void setAssessmentAnalysis(const std::string &grade, const std::string &exam);
    void addgrades_subjects(QVBoxLayout *vteacher);
    void DeleteTeacher(int code);
    void DeleteLayouts(QLayout *layout); // reserving the first and the last items
    void clearlayout(QLayout *layout);   // taking at 0:deleting everything in the layout
    QString GetGrade(const double &pts);
    int GetGradePoint(const QString &subject, const double &marks);
    std::vector<QHBoxLayout *> templayouts;
    LearnersListperGrade GetSubjectLearners(int code, const std::string &subj, const std::string &grade, const std::string &exam,
                                            bool full_paper = false, int paper_nmber = 0);
    void EnterMarks(const LearnersListperGrade &students, const std::string &gradein, const std::string &subject, const std::string &exam,
                    int paper_number = 0, bool full_paper = false);
    void EditingMarks(const LearnersListperGrade &students, const std::string &subject, const std::string &exam,
                      int paper_number = 0, bool full_paper = false);

    std::map<std::string, ScoreRow> inputscore_tracker;
    QVBoxLayout *enterscorelayout;
    void saving_scores(const std::string &exam, const std::string &subject, int max, int paper_number = 0, bool full_paper = false,
                       std::function<void(bool)> finished = nullptr);
    void adaptiveScreenSize();
    SchoolClient client;
    std::string LoadFile(const std::string &path);
    void meritStatistics(ExportMerit &sta);
    void AnalysisBreakdown(QXlsx::Document &xlsx, const ExportMerit &data);
    void MeritList(QXlsx::Document &xlsx, const ExportMerit &data);
    void GetLatestInvoice_Receipt();
    void buildClassListpdf(const QString &filepath, const QString &grade_name, const School::StudentList &studentlist);

private slots:
    void onStudentClicked();
    void AddStudentClicked();
    void ChangeSubjectClicked();
    void SearchStudentClicked();

    void onTeacherClicked();
    void onAddTeacherClicked();
    void onRemoveTeacherClicked();
    void onViewTeachersClicked();
    void onTeacherRoleClicked();

    void onGradeClicked();
    void onCreateGradeClicked();
    void onViewGradesClicked();
    void onUpdateGradeClicked();

    void onExamClicked();
    void onCreateExamClicked();
    void onMyGradesClicked();
    void onManageExamClicked();

private:
    UserSchool school_details;

    // CreateSchoolpage
    QWidget *createschoolpage = nullptr;
    void buildcreateschoolpage();
    void buildschoolpage();
    QWidget *schoolpage = nullptr;

    std::vector<std::pair<QCheckBox *, QComboBox *>> grade_rows;
    std::vector<QCheckBox *> checkbox_vector;
    std::vector<QCheckBox *> checksubjectvec;
    void Generate_StudentReport(const Studentmerit &student, const Return_Grade &grade, const std::string &exam,const TermDates& t_dated);
    std::unordered_map<std::string, std::pair<QWidget *, MeritListModel *>> studegrademodels;

    QTableView *merittable = nullptr;
    QScrollArea *MainScroll = nullptr;
    TeacherModel *teachermodel = nullptr;
    GradeModel *grademodel = nullptr;
    ExamListModel *exammodel = nullptr;
    SubjectModel *subjectmodel = nullptr;
    StudentModel *studentlist = nullptr;
    SchoolModel *schoolmodel = nullptr;

    // main stack widget
    QStackedWidget *stack;
    // pages
    QWidget *homepage;
    QWidget *studentpage;
    QWidget *teacherpage;
    QWidget *gradepage;
    QWidget *exampage;
    QWidget *meritpage = nullptr;
    QWidget *resetpasswordpage = nullptr;
    QWidget *reportformpage = nullptr;

    // teachers sub pages widget
    QWidget *addteacherpage;
    QWidget *viewteacherpage;
    QWidget *teacherrolepage;

    // student pages widget
    QWidget *addstudentpage;
    QWidget *changesubjectpage;
    QWidget *searchstudentpage;
    QWidget *editStudentPage;

    // grade pages widget
    QWidget *addgradepage = nullptr;
    QWidget *viewgradepage = nullptr;
    QWidget *updategradepage = nullptr;

    // exam pages widget
    QWidget *createexampage;
    QWidget *mygradepage;
    QWidget *manageexampage;
    QWidget *examdownloadpage;
    // Home page widgets
    QPushButton *ExamButton, *TeacherButton, *StudentButton, *GradeButton, *HomeButton;
    QLabel *WelcomeLabel;
    QVBoxLayout *vboxhome = nullptr;
    // Student page widgets
    QTableWidget *StudentTable;
    QPushButton *AddStudentButton, *changeSubjectButton, *SearchStudentButton;
    QVBoxLayout *s_vboxlayout = nullptr;
    // Add student page widgets
    QLineEdit *StudentNameInput, *StudentUpiInput;
    QComboBox *studentgradeinput, *sexcombo;
    // change subject student page widgets
    QLineEdit *r_student_upi_input;
    // search student page widgets
    QLineEdit *s_student_upi;
    QTableView *studentTable = nullptr;
    QStandardItemModel *studentModel = nullptr;

    // create grade page widget
    QLineEdit *gnameinput, *gtcodeinput;

    QListView *sublistview;
    // update grade page widgets
    int teachercode{-1};
    QComboBox *gradecombo;
    QString oldgradename;

    // create teacher page widgets
    QLineEdit *t_nameinput1, *t_codeinput, *t_nameinput2, *t_nameinput3;
    std::vector<std::pair<QComboBox *, QComboBox *>> grds_subjects;
    QVBoxLayout *vteacherlayout;
    QString t_username;
    // teacher list
    QTableView *teacherTable = nullptr;
    QStandardItemModel *teacherdisplay = nullptr;
    // remove teacher page widgets
    QListView *widgetlist;
    // adding role
    QComboBox *codecombo;
    QVBoxLayout *vrolelayout;
    std::vector<std::pair<QCheckBox *, School::GradeSub>> gradeCheckContainer;
    QLabel *namelabel = nullptr;
    QLabel *deletlabel = nullptr;
    QLineEdit *nameinput = nullptr;
    QPlainTextEdit *subjectText{nullptr}, *title{nullptr};
    QVBoxLayout *checkboxLayout = nullptr;
    int currentTeacherCode{-1};
    QPushButton *addsubbtn{nullptr}, *backbtn{nullptr}, *savebtn{nullptr}, *delbtn;

    // combined exam widgets
    QMap<QCheckBox *, QLineEdit *> combinedexam_tracker;
    QVector<QCheckBox *> combinedexam_grades;
    QVector<QHBoxLayout*>examrowlayout_tracker;
    void CreateCombinedExam(QVBoxLayout  *v_layout);

    // create exam page
    QLineEdit *examnameinput;
    QComboBox *termcombo;
    // manage exampage
    QVBoxLayout *mangeexamlayout = nullptr;
    QVector<QHBoxLayout *> examlayouttracker;

    void buildClassListPage();
    QWidget *classlistpage = nullptr;
    // setup functions
    void SetupHomePage();
    void SetupStudentPage();
    void SetupTeacherPage();
    void SetupGradePage();
    void SetupExamPage();
    void SetupMeritPage();
    void SetupLoginPage();
    void SetupResetPasswordPage();

    // build teacher subpages
    void buildaddteacherpage();
    void buildviewteacherpage();
    void buildteacherrolepage(int code);
    void buildreportformpage();
    void initTeacherRolePage();

    // build student subpages
    void buildAddStudentPage();
    void buildChangeSubjectPage();
    void buildSearchStudentPage();
    void buildEditStudentPage(const std::string &adm);

    // build grade subpages
    void buildcreategradepage();
    void buildviewgradespage();
    void buildupdategradepage();

    // build Exam subpages
    void buildcreateexampage();
    void buildmygradespage();
    void buildmanageexampage();
    void builddownloadpage();

    // billing page
    QWidget *developerpage = nullptr;
    QWidget *invoicepage = nullptr;
    QWidget *receiptpage = nullptr;
    void buildInvoicePage();
    void buildReceiptPage();
    void builddeveloperpage();

    // my exam grade widgets
    QVBoxLayout *mygradevlayout;
    QWidget *scorepage;

    QWidget *topBar = nullptr;
    QWidget *bottomBar = nullptr;

    // Login page
    QWidget *loginPage = nullptr;
    QLineEdit *loginUserNameEdit = nullptr;
    QLineEdit *loginPasswordEdit = nullptr;
    QPushButton *loginButton = nullptr;
    QLabel *loginStatusLabel = nullptr;
    UserContext currentUser;
    int currentUserCode{-1};
    bool isMainUiBuilt{false};

    bool mainUibuilt = false;
    void tryLogin();
    void buildMainUi();
    QWidget *central = nullptr;
    Receipt latest_receipt;
    Invoice latest_invoice;

    // Analysis buttons
    QPushButton *primarybtn = nullptr;
    QPushButton *juniorbtn = nullptr;
};