#pragma once
#include<grpcpp/grpcpp.h>
#include"School.grpc.pb.h"
#include<string>
#include<memory>
#include<map>

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using School::AddStudentRequest;
using School::Response;
using School::Student;
using School::SchoolService;
using School::RemoveStudentRequest;
using School::StudentList;
using School::AddStudentRequest;
using School::Teacher;
using School::GradeSub;
using School::AddTeacherRequest;
using School::TeachersList;
using School::RemoveTeacherRequest;
using School::AddExamRequest;
using School::AddGradeRequest;
using School::GradeList;
using School::RemoveGradeRequest;
using School::Grade;
using School::UpdateGradeRequest;
using School::AddScoreRequest;
using School::ExamReportRequest;
using School::ExamReport;
using School::SubjectScore;
using School::add_subject_score;
using School::UpdateSubjectsRequest;
using School::GetStudentsperSubjectRequest;
using School::LearnersListperGrade;
using School::studentforteacher;
using School::Return_Grade;
using School::Role;
using School::Sex;
using School::teacher_subject;
using School::Exam;
using School::ExamList;
using School::GradeStudentsRequest;
using School::SetExamAnalysedRequest;
using School::Role;
using School::MeritList;
using School::MeritListRequest;
using School::StudentMerit;
using School::getloadedsubjectsrequest;
using School::setloadedsubjectrequest;
using School::SubjectList;

class SchoolClient{
    public:
        SchoolClient(){}
        SchoolClient(std::shared_ptr<Channel>channel):stub_(SchoolService::NewStub(channel)){}
             
        std::string AddStudent(const std::string& name,Sex sex,const std::string& upi,const std::string& grade,const std::string& school_id,
            const std::string& userid);
        std::string EditStudentDetails(const School::Student& student,const std::string& school_id,const std::string&user);
        bool RemoveStudent(const std::string& upi,const std::string& school_id,const std::string& userid);
        StudentList GetStudents(const std::string& school_id,const std::string& userid);
        std::string DeleteStudentSubject(const std::string&user,const std::string& upi,const std::string& schoolid,
            std::vector<std::string>&&subjects);
        
        std::string AddTeacher(const Teacher& teacher,const School::loginDetails& login,const std::string& school_id,const std::string& userid);
        TeachersList GetTeachers(const std::string& school_id,const std::string& userid);
        bool RemoveTeacher(int code,const std::string& school_id,const std::string& userid);
        std::string UpdateSubjects(const std::string& school_id,const std::vector<GradeSub>& subjects,int t_code,
                    const std::string& userid);
        std::string DeleteTeacherSubject(const std::string&user,int t_code,const std::string& schoolid,
                    const std::vector<School::GradeSub>& grade_subjects);

        bool AddExam(const std::string& exam_name,int term,const std::vector<std::pair<std::string,bool>>& grades,
            const std::string& school_id,const std::string& userid);
        ExamList GetExams(const std::string& school_id,const std::string& userid);
        std::string AddGrade(const Grade& grade,const std::vector<std::pair<int,std::string>>& l_areas,const std::string& school_id,
            const std::string& userid,const std::string& level="");
        bool RemoveGrade(const std::string& grade_name,const std::string& school_id,const std::string& userid);
        GradeList FindGrades(const std::string& school_id,const std::string& userid);
        std::string UpdateGrade(int t_code,const std::string& current_grade,const std::string& school_id,const std::string& userid,const std::string& new_name="",
        const std::vector<std::pair<int,std::string>>& subj_code={});

        bool AddStudentScore(const add_subject_score& score,const std::string& school_id,const std::string& userid,int out_of);
        ExamReport StudentExamReport(const std::string& upi,const std::string& exam_name,const std::string& school_id,const std::string& userid);
        LearnersListperGrade LearnersListforSubject(int code,const std::string& subject,const std::string& grade,
            const std::string& exam,const std::string& school_id,const std::string& userid,bool full_paper=false,int p_number=0);
        StudentList FindGradeStudents(const std::string& grade,const std::string& school_id,const std::string& userid);
        void setExamAnalyzed(const std::string& grdname,const std::string& examname,bool analysis,
            const std::string& school_id,const std::string& userid);

        MeritList FetchStudentsScores(const std::string& grade,const std::string& exam,const std::string& school_id,
            const std::string& userid,bool full_paper);
        std::string setLoadedSubjects(const std::string& grade,const std::string& examname,const std::string& subject,
        const std::string& school_id,const std::string& userid,bool full_paper=false,int paper_number=0);
        SubjectList fetchLoadedSubjects(const std::string& grade, const std::string& exam,const std::string& school_id,const std::string& userid);
        School::Teacher TeacherLogin(const std::string& username,const std::string& password);
        std::string ResetPassword(const std::string& username,const std::string& newpassword);

        std::string Delete_GradeSubjects(const std::string& grade,const std::string& school_id,
            const std::vector<std::pair<int,std::string>>&s,const std::string& userid);
        std::string CreateSchool(const School::school& new_school);
        School::school GetSchoolDetails(const std::string& school_id,const std::string& userid);
        std::string AddSubjects_to_Student(const std::vector<std::string>&subjects,const std::string& upi,
            const std::string& school_id,const std::string& userid);
        void createschool();

        //billing methods
        std::string AddInvoice(const School::Invoice& invoice,const std::string& user);
        School::InvoiceList fetchInvoiceList(const std::string& school_id,const std::string& user);
        std::string AddReceipt(School::Receipt& receipt,const std::string& user);
        School::ReceiptList fetchReceiptList(const std::string& school_id,const std::string& user);

    private:
        std::unique_ptr<SchoolService::Stub>stub_;
    
};