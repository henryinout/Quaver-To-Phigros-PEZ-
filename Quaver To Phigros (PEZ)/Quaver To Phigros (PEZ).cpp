// Quaver To Phigros (PEZ)
// I will try my best not to use AI to code this because
// I don't know, EMME is art, using AI coding seems to be sabotajing bruh how to spell sabotaging oh there it is
// Don't ask me why I'm writing in C++, because I am dumb and I don't know how to use other languages.

// Also, Since not that many people will open this, I guess I would say I am also practicing on this map, but its so hard I can only play last part
// How do people even really read this map tf

// Project Created on 2026/6/1
// Credits: WilliamQiufeng for teaching me understand SSF, dude why people understand thest things so fast I am dumb
// Credits: Emik & Aster (Creator of EMME) and Quaver Community, Quaver is just so fun, go play it!
// Don't think, Just Code.

#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>
#include <sstream>
#include <vector>

struct ScrollVelocity {
    double tim;
    double vel;
};

struct KeyObjects {
    std::string TimingGroup = "$Default";
    int lane = 0;
    bool isLN = false;
    double tim = 0;
    double endtim = 0;
    int objIndex = 0;
};

struct Layer {
    std::string name;
    std::vector<ScrollVelocity> scrollVelo;
    std::vector<KeyObjects> objects;
    std::vector<ScrollVelocity> SSF;
};


std::vector<KeyObjects> Notes;
std::vector<Layer> TimingGroups;
int TotalObjectCount = 0;

void EnterPastObj(KeyObjects& Obj) {

    Obj.objIndex = TotalObjectCount + 1;

    for(int i = 1; i < TimingGroups.size();i++) {
        if (Obj.TimingGroup == TimingGroups[i].name) {
            TimingGroups[i].objects.push_back(Obj);
            return;
        }
	}

    std::vector<ScrollVelocity> NewTimingGroup;
    Layer newLayer;
    newLayer.name = Obj.TimingGroup;
    newLayer.scrollVelo = NewTimingGroup;
    TimingGroups.push_back(newLayer);

    for (int i = 1; i < TimingGroups.size();i++) {
        if (Obj.TimingGroup == TimingGroups[i].name) {
            TimingGroups[i].objects.push_back(Obj);
            return;
        }
    }

    std::cout << "ERROR IN ENTER PAST OBJECT" << std::endl;
    Sleep(3000);
    return;
}


void EnterPastSV(ScrollVelocity& SV, bool& SSFVal, std::string CurrentTG) {
    
  //  std::cout << CurrentTG << std::endl;
  //  for (int i = 0; i < TimingGroups.size(); i++) {
		//std::cout << "Timing Group " << i + 1 << " Name: : " << TimingGroups[i].name << std::endl;
  //      if (TimingGroups[i].name == CurrentTG) {
  //          std::cout << "well yes!" << std::endl;
  //      }
  //  }
  //  Sleep(3000);

    for (int i = 0; i < TimingGroups.size(); i ++) {
        if (TimingGroups[i].name == CurrentTG) {
			//std::cout << "Now Entering SV/SSF into Timing Group: " << TimingGroups[i].name << std::endl;
            if (SSFVal) {
                TimingGroups[i].SSF.push_back(SV);
                return;
            }
            else {
                TimingGroups[i].scrollVelo.push_back(SV);
                return;
            }
        }
    }

    std::cout << "ERROR IN ENTER PAST SV" << std::endl;
    return;
}

int main() {

    std::cout << "Please Drag the File you want to convert here, and press Enter." << std::endl;

    std::string filePath;
    std::getline(std::cin, filePath);

    if (!filePath.empty() && filePath.front() == '"' && filePath.back() == '"') {
        filePath = filePath.substr(1, filePath.size() - 2);
    }

    std::ifstream file(filePath);

    if (!file.is_open()) {
        std::cout << "oof, I cannot open it sorry xwx and I will close in 20 seconds!" << std::endl;
        Sleep(20000);
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::stringstream fileContent(buffer.str());


    file.close();

    //std::cout << "I have read total of " << fileContent.str().size() << " characters, and I will start converting it now!" << std::endl;

    //1. okay first I need get all TimingGroup name out

 //   size_t TGbegin = fileContent.str().find("EditorLayers:");
 //   if (TGbegin == std::string::npos) {
 //       std::cout << "Can't find EditorLayers: tag!" << std::endl;
 //       return 1;
 //   }

    //size_t TGend = fileContent.str().find("CustomAudioSamples:");
    //if (TGend == std::string::npos) {
 //       std::cout << "Can't find CustomAudioSamples: tag!" << std::endl;
 //       return 1;
 //   }

    //std::string TimingGroupBlock = fileContent.str().substr(TGbegin, TGend - TGbegin);

    //std::cout << "Timing Group Block Length: " << TimingGroupBlock.size() << std::endl;

 //   std::stringstream TGContent(TimingGroupBlock);
 //   std::string Scanner;
 //   std::vector<ScrollVelocity> EmptyVelList;

    //while (std::getline(TGContent, Scanner)) {

 //       if (!Scanner.empty() && Scanner.back() == '/r') {
 //           Scanner.pop_back();
 //       }

 //       if (Scanner.find("Name") != std::string::npos) {
    //		std::string NewName = Scanner.substr(Scanner.find("Name") + 6, Scanner.size() - Scanner.find("Name") - 6);
    //		TimingGroups.push_back({NewName, EmptyVelList});
 //       }
 //   }
 //
 //   TimingGroups.push_back({ "Unnecessary1", EmptyVelList });
 //   TimingGroups.push_back({ "Unnecessary2", EmptyVelList });
 //   TimingGroups.push_back({ "Unnecessary3", EmptyVelList });
 //   TimingGroups.push_back({ "Unnecessary4", EmptyVelList });

    //for (int i = 0; i < TimingGroups.size(); i++) {
 //       std::cout << "Timing Group " << i + 1 << ": " << TimingGroups[i].name << std::endl;
 //   }

    //Okay, Looks Like I don't understand Quaver Format at all! Why there is something called Unnecessary1 ~ 4?
    //I assume it is no SSF , pure SV, maybe I will just manually push back it. Anyways, at least I think I will fix that later.
    //Oh well ok so actually EditorLayer is useless for Timing Groups, Good To Know!


    // 2. Get All Objects
    size_t NoteBegin = fileContent.str().find("HitObjects:");
    if (NoteBegin == std::string::npos) {
        std::cout << "Can't find HitObjects tag!" << std::endl;
        return 1;
    }

    size_t NoteEnd = fileContent.str().find("TimingGroups:");
    if (NoteEnd == std::string::npos) {
        std::cout << "Can't find TimingGroups tag!" << std::endl;
        return 1;
    }

    std::string NoteBlock = fileContent.str().substr(NoteBegin, NoteEnd - NoteBegin);

    std::cout << "Note Block Length: " << NoteBlock.size() << std::endl;

    std::stringstream NBContent(NoteBlock);
    std::string Scanner;
    KeyObjects NewObj;
    KeyObjects EmptyObj;
    std::vector<ScrollVelocity> EmptyVelList;
    TimingGroups.push_back({ "$Default" , EmptyVelList });


    while (std::getline(NBContent, Scanner)) {

        if (!Scanner.empty() && Scanner.back() == '\r') {
            Scanner.pop_back();
        }

        if (Scanner.find("StartTime:") != std::string::npos) {
            EnterPastObj(NewObj);
            TotalObjectCount++;
            NewObj = EmptyObj;
            std::string TimeStamp = Scanner.substr(Scanner.find("StartTime:") + 11, Scanner.size() - Scanner.find("StartTime:") - 11);
            NewObj.tim = std::stod(TimeStamp);
        }

        if (Scanner.find("Lane:") != std::string::npos) {
            std::string Lane = Scanner.substr(Scanner.find("Lane:") + 6, Scanner.size() - Scanner.find("Lane:") - 6);
            NewObj.lane = std::stoi(Lane);
        }

        if (Scanner.find("TimingGroup:") != std::string::npos) {
            std::string TGName = Scanner.substr(Scanner.find("TimingGroup:") + 13, Scanner.size() - Scanner.find("TimingGroup:") - 13);
            NewObj.TimingGroup = TGName;
        }

        if (Scanner.find("EndTime:") != std::string::npos) {
            std::string TimeStampEnd = Scanner.substr(Scanner.find("EndTime:") + 9, Scanner.size() - Scanner.find("EndTime:") - 9);
            NewObj.endtim = std::stod(TimeStampEnd);
            NewObj.isLN = true;
        }
    }

    EnterPastObj(NewObj);
    TotalObjectCount++;

    std::cout << "Total Object Count: " << TotalObjectCount << std::endl;

    for (int i = 0; i < TimingGroups.size(); i++) {
        std::cout << "Timing Group " << i + 1 << ": " << TimingGroups[i].name << std::endl;
    }

    for (int i = 0; i < TimingGroups.size(); i++) {
        std::cout << "Timing Group " << i + 1 << " has " << TimingGroups[i].objects.size() << " objects." << std::endl;
    }

    std::cout << "Showcasing First 10 Objects From Each Timing Group:" << std::endl;

    for (int i = 0; i < TimingGroups.size(); i++) {
        std::cout << "Timing Group " << i + 1 << ": " << TimingGroups[i].name << std::endl;
        for (int j = 0; j < TimingGroups[i].objects.size() && j < 10; j++) {
            std::cout << "Object " << j + 1 << ": Time: " << TimingGroups[i].objects[j].tim << " Lane: " << TimingGroups[i].objects[j].lane;
            if (TimingGroups[i].objects[j].isLN) {
                std::cout << " End Time: " << TimingGroups[i].objects[j].endtim;
            }
            std::cout << " Objecct Index: " << TimingGroups[i].objects[j].objIndex;
            std::cout << std::endl;
        }
    }


    //3. Get All Timing Groups and SSF
    size_t TGbegin = fileContent.str().find("TimingGroups:");
    if (TGbegin == std::string::npos) {
        std::cout << "Can't find TimingGroups: tag!" << std::endl;
        return 1;
    }

    std::string TGBlock = fileContent.str().substr(TGbegin);

    std::cout << "TG Block Length: " << TGBlock.size() << std::endl;

    std::stringstream TGContent(TGBlock);
    std::string currentTG = "";
    bool IsSSF = false;
    ScrollVelocity NewSV = { 0, 0 };
    ScrollVelocity EmptySV = { 0, 0 };

    while (std::getline(TGContent, Scanner)) {
        if (Scanner.find("!ScrollGroup") != std::string::npos) {
            currentTG = Scanner.substr(2, Scanner.find("!ScrollGroup") - 4);
        }

        if (Scanner.find("ScrollVelocities:") != std::string::npos) {
            IsSSF = false;
        }

        if (Scanner.find("ScrollSpeedFactors:") != std::string::npos) {
            IsSSF = true;
        }

        if (Scanner.find("StartTime:") != std::string::npos) {
            NewSV.tim = std::stod(Scanner.substr(Scanner.find("StartTime:") + 11));
        }

        if (Scanner.find("Multiplier:") != std::string::npos) {
            NewSV.vel = std::stod(Scanner.substr(Scanner.find("Multiplier:") + 12));
            EnterPastSV(NewSV, IsSSF, currentTG);
            NewSV = EmptySV;
        }
        
        //Format: Piano: !ScrollGroup
    }

    for (int i = 0; i < TimingGroups.size(); i++) {
        std::cout << "TimingGroup: " << i + 1 << " TimingGroupName: " << TimingGroups[i].name << std::endl;
        std::cout << "This Timing Group Have: " << TimingGroups[i].scrollVelo.size() << " SVs and " << TimingGroups[i].SSF.size() << " SSFs. Moreover, this TimingGroup have " << TimingGroups[i].objects.size() << " Notes!" << std::endl;
        std::cout << std::endl;
    }

    //Ok! I think we are all good!


    //3: Math time!
    //Source From: https://pgrfm.miraheze.org/wiki/Re:PhiEdit?variant=zh-hk
    //Coordinate System: [-675, 675] x [-450, 450]
    //At Speed of 10, Every Second note will Move 1200px.
    //Ok fuck my math!
    //Scroll Velocity = 1 -> Speed of 10
    //Ok why not we just first deal with 

    return 0;
}