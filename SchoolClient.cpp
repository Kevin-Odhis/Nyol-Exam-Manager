#include "SchoolClient.h"
std::string SchoolClient::AddStudent(const std::string &name, Sex sex, const std::string &upi, const std::string &grade,
                                     const std::string &school_id, const std::string &userid)
{
    try
    {
        AddStudentRequest request;
        request.set_school_id(school_id);
        Student *student = request.mutable_student();
        student->set_name(name);
        student->set_upi_no(upi);
        student->set_grade(grade);
        student->set_gender(sex);

        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->AddStudent(&context, request, &reply);
        if (status.ok())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::EditStudentDetails(const School::Student &learner, const std::string &school_id, const std::string &user)
{
    try
    {
        School::EditStudentDetailsRequest request;
        request.set_school_id(school_id);
        School::Student *student = request.mutable_student();
        student->CopyFrom(learner);

        Response reply;
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->EditStudentDetails(&context, request, &reply);
        if (status.ok())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ":" + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
bool SchoolClient::RemoveStudent(const std::string &upi, const std::string &school_id, const std::string &userid)
{
    try
    {
        RemoveStudentRequest request;
        request.set_upi_no(upi);
        request.set_school_id(school_id);

        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->RemoveStudent(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.success();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
StudentList SchoolClient::FetchStudentsByGrade(const std::string &grade, const std::string &school_id, const std::string &userid){
    try
    {
        School::GradeStudentsRequest request;
        request.set_grade(grade);
        request.set_school_id(school_id);

        StudentList reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->GradeStudents(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
StudentList SchoolClient::GetStudents(const std::string &school_id, const std::string &userid)
{
    try
    {
        // google::protobuf::Empty request;
        School::FindStudentsRequest request;
        request.set_school_id(school_id);
        StudentList reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->GetStudents(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::DeleteStudentSubject(const std::string &user, const std::string &upi, const std::string &schoolid,
                                               std::vector<std::string> &&subjects)
{
    try
    {
        School::DeleteSubjectRequest request;
        request.set_student_upi(upi);
        request.set_school_id(schoolid);
        if (subjects.empty())
        {
            return "Select subject(s) to remove";
        }
        for (const auto &item : subjects)
        {
            request.add_subjects(item);
        }
        Response response;
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", schoolid);
        Status status = stub_->DeleteStudentSubject(&context, request, &response);
        if (status.ok())
            return response.message();
        throw std::runtime_error(std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}

std::string SchoolClient::AddTeacher(const Teacher &teacher, const School::loginDetails &login, const std::string &school_id,
                                     const std::string &userid)
{
    try
    {
        AddTeacherRequest request;
        request.set_school_id(school_id);
        Teacher *teacher_ptr = request.mutable_teacher();
        *teacher_ptr = teacher;
        School::loginDetails *user = request.mutable_login();
        user->set_username(login.username());
        user->set_password(login.password());
        for (const auto &grd : teacher.grade_subs())
        {
            GradeSub *grade_sub = request.add_grade_subs();
            grade_sub->set_grade(grd.grade());
            grade_sub->set_subject(grd.subject());
        }
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->AddTeacher(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
TeachersList SchoolClient::GetTeachers(const std::string &school_id, const std::string &userid)
{
    try
    {
        // google::protobuf::Empty request;
        School::GetTeachersRequest request;
        request.set_school_id(school_id);
        TeachersList reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->GetTeachers(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
bool SchoolClient::RemoveTeacher(int code, const std::string &school_id, const std::string &userid)
{
    try
    {
        RemoveTeacherRequest request;
        request.set_school_id(school_id);
        request.set_code(code);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->RemoveTeacher(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.success();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::UpdateAdminRole(const School::UpdateAdminRoleRequest &request, const std::string &userid)
{
    try
    {
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", request.schoolid());

        Status status = stub_->UpdateAdminRole(&context, request, &reply);
        if (status.ok())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::UpdateSubjects(const std::string &school_id, const std::vector<GradeSub> &subjects,
                                         int t_code, const std::string &userid)
{
    try
    {
        UpdateSubjectsRequest request;
        request.set_school_id(school_id);
        request.set_teacher_code(t_code);
        for (const auto &sub : subjects)
        {
            GradeSub *grade_sub = request.add_new_subjects();
            *grade_sub = sub;
        }
        Response reply;
        ClientContext context;
        context.AddMetadata("schoolid", school_id);
        context.AddMetadata("userid", userid);
        Status status = stub_->UpdateSubjects(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::DeleteTeacherSubject(const std::string &user, int t_code,
                                               const std::string &schoolid, const std::vector<School::GradeSub> &grade_subjects)
{
    try
    {
        School::DeleteTeacherSubjectRequest request;
        request.set_teachercode(t_code);
        request.set_school_id(schoolid);
        for (const auto &item : grade_subjects)
        {
            School::GradeSub *grade = request.add_subjects();
            grade->CopyFrom(item);
        }

        Response response;
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", schoolid);
        Status status = stub_->DeleteTeacherSubject(&context, request, &response);
        if (status.ok())
            return response.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
bool SchoolClient::AddExam(const std::string &exam_name, int term,int year,const std::vector<std::pair<std::string, bool>> &grades,
                           const std::string &school_id, const std::string &userid)
{
    try
    {
        AddExamRequest request;
        request.set_school_id(school_id);
        request.set_name(exam_name);
        request.set_term(term);
        request.set_year(year);
        for (const auto &grad : grades)
        {
            School::exam_grade *sele = request.add_grades();
            sele->set_grade(grad.first);
            sele->set_full_paper(grad.second);
        }
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->AddExam(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.success();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::AddCombinedExam(const School::AddCombinedExamRequest& request,const std::string& userid){
    try{
        School::AddCombinedExamRequest addexamrequest;
        addexamrequest.CopyFrom(request);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid",userid);
        context.AddMetadata("schoolid",addexamrequest.school_id());
        Status status=stub_->AddCombinedExam(&context,addexamrequest,&reply);
        if(status.ok()){
            return reply.message();
        }
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message()); 
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::AddExamToGrade(const School::AddExamToGradeRequest& request,const std::string &userid){
    try
    {
        School::AddExamToGradeRequest req;
        req.CopyFrom(request);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", request.schoolid());
        Status status = stub_->AddExamToGrade(&context, req, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
ExamList SchoolClient::GetExams(const std::string &school_id, const std::string &userid)
{
    try
    {
        // google::protobuf::Empty request;
        School::FindExamRequest request;
        request.set_school_id(school_id);
        ExamList reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);

        Status status = stub_->FindExams(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::AddGrade(const Grade &grade, const std::vector<std::pair<int, std::string>> &l_areas,
                                   const std::string &school_id, const std::string &userid, const std::string &level)
{
    try
    {
        AddGradeRequest request;
        if (!level.empty())
        {
            School::Category cate=School::Category::SECONDARY;
            if (School::Category_Parse(level, &cate))
            {
                request.set_level(cate);
            }
        }
        request.set_school_id(school_id);
        Grade *grad = request.mutable_grade();
        *grad = grade;
        for (const auto &subs : l_areas)
        {
            School::grade_subject *grdsubs = request.add_subjects();
            grdsubs->set_subject(subs.second);
            grdsubs->set_code(subs.first);
        }
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->AddGrade(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
bool SchoolClient::RemoveGrade(const std::string &grade_name, const std::string &school_id, const std::string &userid)
{
    try
    {
        RemoveGradeRequest request;
        request.set_school_id(school_id);
        request.set_name(grade_name);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->RemoveGrade(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.success();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
GradeList SchoolClient::FindGrades(const std::string &school_id, const std::string &userid)
{
    try
    {
        // google::protobuf::Empty request;
        School::FindGradesRequest request;
        request.set_school_id(school_id);
        GradeList reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->FindGrades(&context, request, &reply);
        if (status.ok())
        {
            return reply;
        }
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
std::string SchoolClient::UpdateGrade(int t_code, const std::string &current_grade, const std::string &school_id, const std::string &userid, const std::string &new_name,
                                      const std::vector<std::pair<int, std::string>> &subj_code)
{
    try
    {
        UpdateGradeRequest request;
        request.set_school_id(school_id);
        request.set_code(t_code);
        request.set_name(current_grade);
        request.set_newname(new_name);
        if (!subj_code.empty())
        {
            for (const auto &sub : subj_code)
            {
                School::grade_subject *grdsub = request.add_subjects();
                grdsub->set_code(sub.first);
                grdsub->set_subject(sub.second);
            }
        }
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->UpdateGrade(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
bool SchoolClient::AddStudentScore(const Add_bulk_ScoreRequest &score, const std::string &school_id, const std::string &userid)
{
    try
    {
        Add_bulk_ScoreRequest request;
        request.CopyFrom(score);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->AddStudentScore(&context, request, &reply);
        if (status.ok())
            return reply.success();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + status.error_message());
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occurred!");
    }
}
ExamReport SchoolClient::StudentExamReport(const std::string &upi, const std::string &exam_name, const std::string &school_id,
                                           const std::string &userid)
{
    try
    {
        ExamReportRequest request;
        request.set_school_id(school_id);
        request.set_upi(upi);
        request.set_exam_name(exam_name);
        ExamReport reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->StudentExamReport(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
LearnersListperGrade SchoolClient::LearnersListforSubject(int code, const std::string &subject,
            const std::string &grade, const std::string &exam, const std::string &school_id, const std::string &userid, bool full_paper, int pp)
{
    try
    {
        GetStudentsperSubjectRequest request;
        request.set_school_id(school_id);
        request.set_code(code);
        request.set_subject(subject);
        request.set_grade_name(grade);
        request.set_exam_name(exam);
        request.set_full_paper(full_paper);
        request.set_paper_number(pp);

        LearnersListperGrade reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->ListofLearnersbyGrade_Subject(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
StudentList SchoolClient::FindGradeStudents(const std::string &grade, const std::string &school_id, const std::string &userid)
{
    try
    {
        GradeStudentsRequest request;
        request.set_school_id(school_id);
        request.set_grade(grade);

        StudentList reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);

        Status status = stub_->GradeStudents(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
void SchoolClient::setExamAnalyzed(const std::string &gradename, const std::string &name, bool analysis,
                                   const std::string &school_id, const std::string &userid)
{
    try
    {
        SetExamAnalysedRequest request;
        request.set_school_id(school_id);
        request.set_exam_name(name);
        request.set_grade_name(gradename);
        request.set_analysis_status(analysis);

        Response response;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->SetExamAnalysed(&context, request, &response);
        if (!status.ok())
        {
            throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
        }
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
MeritList SchoolClient::FetchStudentsScores(const std::string &grade, const std::string &exam, const std::string &school_id,
                                            const std::string &userid, bool p)
{
    try
    {
        MeritListRequest request;
        request.set_full_paper(p);
        request.set_school_id(school_id);
        request.set_examname(exam);
        request.set_gradename(grade);
        MeritList response;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);

        Status status = stub_->GradeMeritList(&context, request, &response);
        if (status.ok())
            return response;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
MeritList SchoolClient::FetchCombinedExamMerit(const School::CombinedMeritRequest& request,const std::string& userid){
    try{
        School::MeritList response;
        ClientContext context;
        context.AddMetadata("userid",userid);
        context.AddMetadata("school_id",request.school_id());
        Status status=stub_->GetCombinedExamMerit(&context,request,&response);
        if(status.ok())return response;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::setLoadedSubjects(const std::string &grade, const std::string &examname,
                                            const std::string &subject, const std::string &school_id, const std::string &userid, bool full_paper, int paper_number)
{
    try
    {
        setloadedsubjectrequest request;
        request.set_school_id(school_id);
        request.set_exam_name(examname);
        request.set_grade_name(grade);
        request.set_subject(subject);
        request.set_full_paper(full_paper);
        request.set_paper_number(paper_number);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->setLoadedSubjects(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": Loading error " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error("Internal error " + std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
SubjectList SchoolClient::fetchLoadedSubjects(const std::string &grade, const std::string &exam, const std::string &school_id,
                                              const std::string &userId)
{
    try
    {
        getloadedsubjectsrequest request;
        request.set_school_id(school_id);
        request.set_exam_name(exam);
        request.set_grade_name(grade);
        SubjectList response;
        ClientContext context;
        context.AddMetadata("userid", userId);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->fetchLoadedSubjects(&context, request, &response);
        if (status.ok())
            return response;
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
School::Teacher SchoolClient::TeacherLogin(const std::string &username, const std::string &password)
{
    try
    {
        School::LoginRequest request;
        School::loginDetails *details = request.mutable_verify();
        details->set_username(username);
        details->set_password(password);
        School::Teacher reply;
        size_t pos = username.find("@");
        std::string school_id;
        if (pos != std::string::npos)
        {
            school_id = username.substr(pos + 1);
        }
        ClientContext context;
        context.AddMetadata("userid", username);
        context.AddMetadata("schoolid", school_id);

        Status status = stub_->TeacherLogin(&context, request, &reply);
        if (!status.ok())
        {
            throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
        }
        return reply;
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::ResetPassword(const std::string &username, const std::string &newpassword)
{
    try
    {
        School::ResetPasswordRequest request;
        request.set_username(username);
        request.set_newpassword(newpassword);
        size_t pos = username.find("@");
        std::string school_id;
        if (pos != std::string::npos)
        {
            school_id = username.substr(pos + 1);
        }

        Response reply;
        ClientContext context;
        context.AddMetadata("userid", username);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->ResetPassword(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::Delete_GradeSubjects(const std::string &grade, const std::string &school_id,
                                               const std::vector<std::pair<int, std::string>> &s, const std::string &userid)
{
    try
    {
        School::RemoveSubjectRequest request;
        request.set_school_id(school_id);
        request.set_grade_name(grade);
        for (const auto &sub : s)
        {
            School::grade_subject *grdsub = request.add_subjects();
            grdsub->set_code(sub.first);
            grdsub->set_subject(sub.second);
        }
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->RemoveGradeSubject(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::CreateSchool(const School::school &new_school, const std::string &userid, const std::string &school_id)
{
    try
    {
        School::AddSchoolRequest request;
        School::school *details = request.mutable_details();
        details->CopyFrom(new_school);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);

        Status status = stub_->CreateSchool(&context, request, &reply);
        if (reply.success() && status.ok())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + " " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
School::school SchoolClient::GetSchoolDetails(const std::string &school_id, const std::string &userid)
{
    try
    {
        School::SchoolDetailsRequest request;
        request.set_school_id(school_id);
        School::SchoolDetails reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);

        Status status = stub_->GetSchoolDetails(&context, request, &reply);
        if (status.ok())
        {
            School::school result;
            result.CopyFrom(reply.details());
            return result;
        }
        throw std::runtime_error(std::to_string(status.error_code()) + " " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::Add_SchoolHead(const School::AddSchoolHeadRequest &request, const std::string &userid)
{
    try
    {
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", request.schoolid());

        Status status = stub_->AddSchoolHead(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::Delete_SchoolHead(const std::string &school_id, const std::string &userid)
{
    try
    {
        School::DeleteSchoolHeadRequest request;
        request.set_schoolid(school_id);
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);

        Status status = stub_->Delete_SchoolHead(&context, request, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
School::SchoolList SchoolClient::GetAllSchools(const std::string &role, const std::string &user, const std::string &school_id)
{
    try
    {
        School::SchoolsRequest request;
        School::Role trole = School::Role::TEACHER;
        if (School::Role_Parse(role, &trole))
        {
            request.set_role(trole);
        }
        else
        {
            throw std::runtime_error("Invalid role provided.");
        }
        School::SchoolList reply;
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->GetSchools(&context, request, &reply);
        if (status.ok())
        {
            return reply;
        }
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::UpdateSchoolDetails(const School::UpdateSchoolRequest& request, const std::string &userid){
    try{
        School::UpdateSchoolRequest req = request;
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", request.school_id());

        Status status = stub_->UpdateSchoolDetails(&context, req, &reply);
        if (status.ok() && reply.success())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + ": " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}

std::string SchoolClient::AddSubjects_to_Student(const std::vector<std::string> &subjects, const std::string &upi,
                                                 const std::string &school_id, const std::string &userid)
{
    try
    {
        School::AddSubjectsRequest request;
        request.set_upi(upi);
        request.set_school_id(school_id);
        for (const auto &sub : subjects)
        {
            School::grade_subject *s_subject = request.add_subjects();
            s_subject->set_subject(sub);
        }
        Response reply;
        ClientContext context;
        context.AddMetadata("userid", userid);
        context.AddMetadata("schoolid", school_id);
        Status status = stub_->AddSubjectsToStudent(&context, request, &reply);
        if (status.ok())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + " " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}

std::string SchoolClient::AddInvoice(const School::Invoice &inv, const std::string &user)
{
    try
    {
        School::AddInvoiceRequest request;
        School::Invoice *invoice = request.mutable_invoice();
        invoice->CopyFrom(inv);
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", inv.schoolid());
        Response reply;

        Status status = stub_->Invoice(&context, request, &reply);
        if (status.ok())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + " " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
School::InvoiceList SchoolClient::fetchInvoiceList(const std::string &school_id, const std::string &user)
{
    try
    {
        School::GetInvoiceRequest request;
        request.set_schoolid(school_id);
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", school_id);
        School::InvoiceList reply;
        Status status = stub_->GetInvoice(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + " " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
std::string SchoolClient::AddReceipt(const School::Receipt &receipt, const std::string &user)
{
    try
    {
        School::AddReceiptRequest request;
        School::Receipt *rec = request.mutable_receipt();
        rec->CopyFrom(receipt);
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", receipt.schoolid());
        Response reply;

        Status status = stub_->Receipt(&context, request, &reply);
        if (status.ok())
            return reply.message();
        throw std::runtime_error(std::to_string(status.error_code()) + " " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}
School::ReceiptList SchoolClient::fetchReceiptList(const std::string &school_id, const std::string &user)
{
    try
    {
        School::GetReceiptRequest request;
        request.set_schoolid(school_id);
        ClientContext context;
        context.AddMetadata("userid", user);
        context.AddMetadata("schoolid", school_id);

        School::ReceiptList reply;
        Status status = stub_->GetReceipt(&context, request, &reply);
        if (status.ok())
            return reply;
        throw std::runtime_error(std::to_string(status.error_code()) + " " + std::string(status.error_message()));
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error(std::string(e.what()));
    }
    catch (...)
    {
        throw std::runtime_error("Unexpected error occured!");
    }
}