#include"Studentmerit.h"
#include<iomanip>
#include<cmath>
#include<algorithm>

int compute_points(const std::string&level){
    
    if(level=="A")return 12;
    else if(level=="A-")return 11;
    else if(level=="B+")return 10;
    else if(level=="B")return 9;
    else if(level=="B-")return 8;
    else if(level=="C+")return 7;
    else if(level=="C")return 6;
    else if(level=="C-")return 5;
    else if(level=="D+")return 4;
    else if(level=="D")return 3;
    else if(level=="D-")return 2;
    else if(level=="E")return 1;
    return 0;
}
int Studentmerit::total_marks(const std::string& category)const{
    int total=0;
    if(category=="SECONDARY"){
         std::vector<std::pair<Subject,int>>sub_rank;
        Subject eng;
        Subject kis;
        for(const auto& item:subjects){
            
            if(item.subject=="English"||item.subject=="Kiswahili"){
                if(item.subject=="English"){eng=item;}
                else{kis=item;}
                continue;
            }
            else if(item.subject=="Mathematics"){
                total+=item.marks;
                continue;
            }
            sub_rank.emplace_back(item,compute_points(item.level));
        }
        if(eng.marks>=kis.marks){
           total+=eng.marks;
            sub_rank.emplace_back(kis,compute_points(kis.level));
        }else{
            total+=kis.marks;
            sub_rank.emplace_back(eng,compute_points(eng.level));
        }

        std::sort(sub_rank.begin(),sub_rank.end(),[](const auto& a,const auto& b){
            return a.second>b.second;
        });
        for(int i{0};i<std::min(5,(int)sub_rank.size());++i){
            const Subject& sub=sub_rank[i].first;
            total+=sub.marks;
        }
        return total;
    }
    else{
        for(const auto& subject:subjects){
        if(subject.marks<0)continue;
        total+=subject.marks;
        }
        return total;
    }
}

int Studentmerit::total_points(const std::string& category)const{
    int points=0;
    if(category=="SECONDARY"){
        std::vector<std::pair<Subject,int>>sub_rank;
        Subject eng;
        Subject kis;
        for(const auto& item:subjects){
            if(item.subject=="English"||item.subject=="Kiswahili"){
                if(item.subject=="English"){eng=item;}
                else{kis=item;}
                continue;
            }
            else if(item.subject=="Mathematics"){
                points+=compute_points(item.level);
                continue;
            }
            sub_rank.emplace_back(item,compute_points(item.level));
        }
        if(eng.marks>=kis.marks){
           points+=compute_points(eng.level);
           sub_rank.emplace_back(kis,compute_points(kis.level));
        }else{
            points+=compute_points(kis.level);
            sub_rank.emplace_back(eng,compute_points(eng.level));
        }

        std::sort(sub_rank.begin(),sub_rank.end(),[](const auto& a,const auto& b){
            return a.second>b.second;
        });
        for(int i{0};i<std::min(5,(int)sub_rank.size());++i){
            const Subject& sub=sub_rank[i].first;
            points+=compute_points(sub.level);
        }
        return points;
    }
    else{
        for(const auto& subject:subjects){
            if(subject.marks<0)continue;
            if(subject.level=="EE1")points+=8;
            else if(subject.level=="EE2")points+=7;
            else if(subject.level=="ME1")points+=6;
            else if(subject.level=="ME2")points+=5;
            else if(subject.level=="AE1")points+=4;
            else if(subject.level=="AE2")points+=3;
            else if(subject.level=="BE1")points+=2;
            else if(subject.level=="BE2")points+=1;
            else{points+=0;}
        }
    return points;
    } 
}

std::string Subject::get_level(const std::string& category)const{
    if(category=="SECONDARY"){
        if(level=="A")return "Excellent work";
        else if(level=="A-")return "Exccellent work";
        else if(level=="B+") return "Good work, keep it up";
        else if(level=="B") return "Good work, aim higher";
        else if(level=="B-")return "Satisfactory, aim higher";
        else if(level=="C+")return "Above Average, can do better";
        else if(level=="C") return "Fair work, aim higher";
        else if(level=="C-") return "Approaching Average, keep working hard";
        else if(level=="D+")return "Needs Improvement";
        else if(level=="D") return "Put more effort";
        else if(level=="D-") return "More effort is needed";
        else if(level=="E") return "Needs support";
        else{return "";}
    }else{
        if(level=="EE1")return "Exceeding Expectation 1";
        else if(level=="EE2")return "Exceeding Expectation 2";
        else if(level=="ME1")return "Meeting Expectation 1";
        else if(level=="ME2")return "Meeting Expectation 2";
        else if(level=="AE1")return "Approaching Expectation 1";
        else if(level=="AE2")return "Approaching Expectation 2";
        else if(level=="BE1")return "Below Expectation 1";
        else if(level=="BE2")return "Below Expectation 2";
        else return "";
        }
    }
    
std::pair<std::string,std::string> Studentmerit::average_level(const std::string& category)const{
    double marks=static_cast<double>(total_points(category));
    int subject_count=static_cast<double>(subjects.size());
    if(subject_count==0) return {"", ""};
    if(category=="SECONDARY")subject_count=7;
    double average=marks/subject_count;
    int pts=static_cast<int>(std::round(average));
    if(category=="SECONDARY"){

        if(pts>=12) return {"A","Excellent work"};
        else if(pts>=11)return {"A-","Exccellent work"};
        else if(pts>=10)return {"B+","Good work, keep it up"};
        else if(pts>=9)return{"B","Good work, aim higher"};
        else if(pts>=8)return{"B-","Satisfactory, aim higher"};
        else if(pts>=7)return {"C+","Above Average, can do better"};
        else if(pts>=6)return {"C","Fair work, aim higher"};
        else if(pts>=5)return{"C-","Approaching Average, "};
        else if(pts>=4)return {"D+","Needs Improvement"};
        else if(pts>=3)return{"D","Put more effort"};
        else if(pts>=2)return{"D-","More effort is needed"};
        else if(pts>=1)return{"E","Needs support"};
        else{return {"",""};}
    }else{
        if(pts>=8)return {"EE1","Exceeding Expectation 1"};
        else if(pts>=7) return {"EE2","Exceeding Expectation 2"};
        else if(pts>=6)return {"ME1","Meeting Expectation 1"};
        else if(pts>=5)return {"ME2","Meeting Expectation 2"};
        else if(pts>=4)return {"AE1","Approaching Expectation 1"};
        else if(pts>=3)return {"AE2","Approaching Expectation 2"};
        else if(pts>=2)return {"BE1","Below Expectation 1"};
        else if(pts>=1)return {"BE2","Below Expectation 2"};
        else return {"", ""};
    }
}