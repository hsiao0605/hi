#include "Day.h"
#include "Grade.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>

namespace {
const Color ink{34, 59, 52, 255}, paper{249, 246, 234, 255}, green{39, 92, 74, 255};
const char* labels[] = {"學業", "健康", "壓力", "社交"};
const char* title = "大學生存日記";
const char* weekdayNames[] = {"星期一", "星期二", "星期三", "星期四", "星期五"};
const char* nextDayLabel = "前往下一天";
const char* weekDone = "本週結束";
const char* coldTitle = "寒流早八，起得來嗎？";
const char* coldDetail = "07:50 / 9°C　班群：今天會點名嗎？";
const char* attendLabel = "衝去上課";
const char* stayLabel = "繼續補眠";
const char* coldCost = "各花 1 點 / 翹課學業 -10";
const char* went[] = {
    "趕到了，今天照常上課。",
    "剛坐下，就聽到自己的名字。",
    "教授發考卷了，還好有來！"
};
const char* stayed[] = {
    "睡醒了，今天平安無事。",
    "班群：剛剛點到你了。",
    "醒來才發現，今天有小考。"
};
const char* quizNotice = "週三電子學小考";
const char* quizGoal = "個人目標";
const char* inviteTitle = "要吃宵夜嗎？我在樓下。";
const char* inviteDetail = "出門放鬆，或留下來準備小考";
const char* supperLabel = "走，吃宵夜";
const char* reviewLabel = "再看一章";
const char* supperCost = "宵夜 $80   /   複習免費";
const char* quizPass = "小考達成個人目標！";
const char* quizMiss = "這次未達個人目標";
const char* quizScore = "應考學業";
const char* quizThreshold = "目標";
const char* ready = "今天要怎麼過？";
const char* done = "今天的行動點已用完";
const char* rested = "睡了一覺，精神好多了。";
const char* sleepLabel = "睡覺休息";
const char* studyLabel = "讀書";
const char* studied = "讀完一章，收好筆記。";
const char* needRest = "健康不足，請先休息";
const char* replay = "再玩這一週";
const char* cost = "消耗 1 點行動點";
const char* recommended = "健康最多 +15   /   壓力最多 -8";
Font font;
void label(const std::string& s, int x, int y, int size, Color color) {
    DrawTextEx(font, s.c_str(), {float(x),float(y)}, float(size), 1, color);
}
void centeredLabel(const char* text, Rectangle bounds, float size, Color color) {
    constexpr float spacing = 1.0f;
    const Vector2 measured = MeasureTextEx(font, text, size, spacing);
    const Vector2 position = {
        bounds.x + (bounds.width - measured.x) * 0.5f,
        bounds.y + (bounds.height - measured.y) * 0.5f
    };
    DrawTextEx(font, text, position, size, spacing, color);
}

void panel(Rectangle rect, Color color) { DrawRectangleRounded(rect, .08f, 8, color); }

Font loadFont() {
    std::string corpus = "行動點剩餘金錢學業健康壓力社交本次變化";
    for (const char* name : weekdayNames) corpus += name;
    corpus += "第週考後掌握設定小考目標輸入分數退格修改開始這一週"
              "單次小考試算等第目前預估已出爐個人";
    for (const char* text : {coldTitle, coldDetail, attendLabel, stayLabel, coldCost})
        corpus += text;
    for (const char* text : went) corpus += text;
    for (const char* text : stayed) corpus += text;
    for (const char* text : {quizNotice, quizGoal, inviteTitle, inviteDetail,
                             supperLabel, reviewLabel, supperCost, quizPass,
                             quizMiss, quizScore, quizThreshold}) corpus += text;
    for (const char* s : {title,nextDayLabel,weekDone,ready,done,rested,sleepLabel,replay,cost,recommended,studyLabel,studied,needRest}) corpus += s;
    corpus += "睡眠不足讀書收益補眠可解除今天電路突然看懂了"
              "吃宵夜再看一章熬夜猜題查看成績整張考卷都是昨晚讀的"
              "有翻到這題教授換題庫了學業健康壓力";
    std::set<int> chars;
    for (int i=32; i<127; ++i) chars.insert(i);
    int count;
    int* values = LoadCodepoints(corpus.c_str(), &count);
    chars.insert(values, values+count);
    UnloadCodepoints(values);
    std::vector<int> glyphs(chars.begin(),chars.end());
    std::vector<std::string> paths;
    if (const char* custom = std::getenv("CAMPUS_FONT")) paths.emplace_back(custom);
    if (const char* home = std::getenv("HOME")) {
        paths.emplace_back(std::string(home) + "/.local/share/fonts/campus-msjh.ttf");
    }
    if (const char* root = std::getenv("WINDIR")) paths.emplace_back(std::string(root)+"/Fonts/msjh.ttc");
    paths.emplace_back("/mnt/c/Windows/Fonts/msjh.ttc");
    paths.emplace_back("/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc");
    for (const auto& path : paths) {
        if (!FileExists(path.c_str())) continue;
        Font candidate = LoadFontEx(path.c_str(), 48, glyphs.data(), int(glyphs.size()));
        if (candidate.texture.id && candidate.texture.id != GetFontDefault().texture.id) return candidate;
    }
    return {};
}
}
int main() {
    constexpr int designWidth = 900;
    constexpr int designHeight = 570;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(designWidth, designHeight, "Campus Survival | Student Diary");
    SetWindowMinSize(450, 285);
    font = loadFont();
    if (!font.texture.id) {
        TraceLog(LOG_ERROR, "Set CAMPUS_FONT to a Traditional Chinese TTF/TTC font.");
        CloseWindow();
        return 1;
    }
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    SetTargetFPS(60);
    campus::Day day;
    bool settingTarget = true;
    bool showingCramCard = false;
    std::string cardEffect;
    std::string targetInput = "65";
    bool replaceDefault = true;
    std::string result;
    const char* lastAction = quizNotice;
    float displayedHealth = day.player.getHealth();
    while (!WindowShouldClose()) {
        const float width = static_cast<float>(GetScreenWidth());
        const float height = static_cast<float>(GetScreenHeight());
        if (width <= 0 || height <= 0) continue;

        Camera2D view{};
        view.zoom = std::min(width / designWidth, height / designHeight);
        view.offset = {
            (width - designWidth * view.zoom) * 0.5f,
            (height - designHeight * view.zoom) * 0.5f
        };

        bool finished = !day.player.getActionPoints();
        bool invite = day.hasSupperInvite();
        Rectangle restButton{465, 405, finished && !invite ? 350.f : 165.f, 58};
        Rectangle studyButton{650, 405, 165, 58};
        const Rectangle cramButton{705, 405, 110, 58};
        if (invite) {
            restButton.width = 110;
            studyButton = {585, 405, 110, 58};
        }
        Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), view);
        bool overRest = CheckCollisionPointRec(mouse, restButton);
        bool overStudy = CheckCollisionPointRec(mouse, studyButton);
        const bool overCram = CheckCollisionPointRec(mouse, cramButton);
        const Rectangle startButton{485, 405, 330, 58};
        const bool settingAtFrameStart = settingTarget;
        if (settingTarget) {
            for (int key = GetCharPressed(); key != 0; key = GetCharPressed()) {
                if (key < '0' || key > '9') continue;
                std::string next = replaceDefault ? "" : targetInput;
                if (next == "0") next.clear();
                if (next.size() >= 3) continue;
                next += static_cast<char>(key);
                if (std::stoi(next) > 100) continue;
                targetInput = next;
                replaceDefault = false;
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !targetInput.empty()) {
                targetInput.pop_back();
                replaceDefault = false;
            }
            const bool submit = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)
                || (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                    && CheckCollisionPointRec(mouse, startButton));
            if (submit && !targetInput.empty()) {
                day.quizTarget = std::stoi(targetInput);
                settingTarget = false;
            }
        }
        auto revealQuiz = [&]() {
            const int score = day.settleMidweekQuiz();
            lastAction = score >= day.quizTarget ? quizPass : quizMiss;
            result = std::string(quizScore) + " " + std::to_string(score)
                   + "   /   " + quizThreshold + " " + std::to_string(day.quizTarget)
                   + " / 考後掌握 " + std::to_string(day.player.getAcademic());
        };
        if (!settingAtFrameStart && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (showingCramCard) {
                if (CheckCollisionPointRec(mouse, startButton)) {
                    showingCramCard = false;
                    revealQuiz();
                }
            } else if (invite && overCram) {
                const auto before = day.player.snapshot();
                if (day.cramForQuiz()) {
                    const auto after = day.player.snapshot();
                    cardEffect = "學業 +" + std::to_string(after.academic - before.academic)
                               + " / 健康 -" + std::to_string(before.health - after.health)
                               + " / 壓力 +" + std::to_string(after.stress - before.stress);
                    showingCramCard = true;
                }
            } else if (day.hasColdMorning() && (overRest || overStudy)) {
                const bool attend = overRest;
                const auto before = day.player.snapshot();
                const int event = static_cast<int>(day.morningLecture());
                day.resolveColdMorning(attend);
                lastAction = attend ? went[event] : stayed[event];

                const auto after = day.player.snapshot();
                auto signedValue = [](int delta) {
                    return (delta >= 0 ? "+" : "") + std::to_string(delta);
                };
                result = "學業 " + signedValue(after.academic - before.academic)
                       + " / 健康 " + signedValue(after.health - before.health)
                       + " / 壓力 " + signedValue(after.stress - before.stress);
            } else if (invite && (overRest || overStudy)) {
                if (day.resolveSupper(overRest)) {
                    revealQuiz();
                }
            } else if (finished && overRest) {
                if (day.player.isWeekEnd()) {
                    day = campus::Day{};
                    settingTarget = true;
                    targetInput = "65";
                    replaceDefault = true;
                } else {
                    day.nextDay();
                }
                result.clear();
                lastAction = day.player.totalDay() == 0 ? quizNotice : ready;
                displayedHealth = day.player.getHealth();
            } else if (!finished && overRest) {
                const auto before = day.player.snapshot();
                day.sleep();
                lastAction = rested;
                result = "學業 -" + std::to_string(before.academic - day.player.getAcademic())
                       + " / 健康 +" + std::to_string(day.player.getHealth() - before.health)
                       + " / 壓力 -" + std::to_string(before.stress - day.player.getStress());
            } else if (!finished && overStudy) {
                const auto before = day.player.snapshot();
                if (day.study()) {
                    lastAction = day.hadStudyBreakthrough() ? "今天電路突然看懂了！" : studied;
                    result = "學業 +" + std::to_string(day.player.getAcademic() - before.academic)
                           + " / 健康 -" + std::to_string(before.health - day.player.getHealth())
                           + " / 壓力 +" + std::to_string(day.player.getStress() - before.stress);
                }
            }
        }
        finished = !day.player.getActionPoints();
        invite = day.hasSupperInvite();
        const bool cold = day.hasColdMorning();
        displayedHealth += (day.player.getHealth()-displayedHealth)*std::min(1.f, GetFrameTime()*12);
        BeginDrawing();
        ClearBackground(paper);
        BeginMode2D(view);
        DrawRectangle(0,0,900,10,green);
        label("CAMPUS SURVIVAL   /   STUDENT DIARY",45,36,17,green);
        label(title,42,65,48,ink);
        const std::string date = "第 " + std::to_string(day.player.week())
                               + " 週   /   " + weekdayNames[day.player.day() - 1];
        label(date,600,80,25,green);
        DrawLine(45,142,855,142,ink);
        panel({45,175,350,340}, {234,233,215,255});
        label("金錢  $"+std::to_string(day.player.getMoney()),70,197,24,ink);
        int stats[]{day.player.getAcademic(),day.player.getHealth(),day.player.getStress(),day.player.getSocial()};
        for(int i=0; i<4; ++i) {
            int y=252+60*i;
            label(labels[i],70,y,22,ink);
            label(std::to_string(stats[i]),315,y,22,ink);
            DrawRectangle(70,y+30,285,7,{208,210,194,255});
            DrawRectangle(70,y+30,int(2.85f*(i==1?displayedHealth:stats[i])),7,green);
        }
        panel({425,175,430,340}, {255,253,247,255});
        label("行動點剩餘  "+std::to_string(day.player.getActionPoints())+" / "+std::to_string(day.dailyLimit()),465,203,22,green);
        const bool weekFinished = finished && day.player.isWeekEnd();
        label(cold ? coldTitle : invite ? inviteTitle : weekFinished ? weekDone : finished ? done : lastAction,462,260,29,ink);
        label(cold ? coldDetail : invite ? inviteDetail : result.empty()
                  ? (day.player.totalDay() == 0 ? std::string(quizGoal) + " " + std::to_string(day.quizTarget) : "讀書 / 睡覺休息")
                  : result,465,323,21,green);
        restButton.width = invite ? 110.f : finished ? 350.f : 165.f;
        studyButton = invite ? Rectangle{585, 405, 110, 58}
                             : Rectangle{650, 405, 165, 58};
        panel(restButton, CheckCollisionPointRec(mouse, restButton) ? ink : green);
        const char* primaryLabel = sleepLabel;
        if (cold) primaryLabel = attendLabel;
        else if (invite) primaryLabel = "吃宵夜";
        else if (finished) primaryLabel = weekFinished ? replay : nextDayLabel;
        centeredLabel(primaryLabel, restButton, invite ? 22 : 26, WHITE);
        if (!finished || invite) {
            const bool enabled = cold || invite || day.canStudy();
            const Color studyColor = enabled ? (overStudy ? ink : green) : GRAY;
            panel(studyButton, studyColor);
            centeredLabel(cold ? stayLabel : invite ? reviewLabel : studyLabel, studyButton, invite ? 22 : 26, WHITE);
            if (invite) {
                panel(cramButton, overCram ? ink : green);
                centeredLabel("熬夜猜題", cramButton, 22, WHITE);
            }
            const Rectangle hintArea{
                restButton.x,
                restButton.y + restButton.height + 4,
                (invite ? cramButton.x + cramButton.width : studyButton.x + studyButton.width) - restButton.x,
                38
            };
            centeredLabel(cold ? coldCost : invite ? "熬夜: 25% +12 / 50% +4 / 25% +0" : enabled ? cost : needRest,
                          hintArea, invite ? 18 : cold ? 20 : 22, ink);
        }
        // Keep the grade visible even after the result message is replaced.
        if (!settingTarget) {
            const bool scored = day.quizScore() >= 0;
            const int score = scored ? day.quizScore() : day.player.getAcademic();
            const auto grade = campus::gradeFor(score);
            const std::string caption = scored ? "單次小考" : "目前預估";
            label(caption + "  " + std::to_string(score) + "   /   "
                  + grade.letter + "   /   GPA " + grade.points, 48, 528, 21, ink);
        } else {
            panel({425,175,430,340}, {255,253,247,255});
            label("設定小考目標", 465, 202, 30, ink);
            label("輸入 0-100 / Backspace 退格修改", 465, 250, 19, green);
            label(targetInput.empty() ? "_" : targetInput, 465, 287, 42, ink);
            if (!targetInput.empty()) {
                const auto grade = campus::gradeFor(std::stoi(targetInput));
                label(std::string("目標等第 ") + grade.letter + "   /   GPA " + grade.points,
                      465, 352, 22, green);
            }
            panel(startButton, targetInput.empty() ? GRAY : green);
            centeredLabel("開始這一週", startButton, 26, WHITE);
        }
        if (invite && !settingTarget) {
            label("熬夜: 健康 -8 / 壓力 +6 / 睡眠不足", 465, 365, 18, ink);
        }
        if (day.isSleepDeprived() && !showingCramCard && !settingTarget) {
            label("睡眠不足 / 讀書收益 -2 / 補眠可解除", 425, 530, 19, green);
        }
        if (showingCramCard) {
            panel({425,175,430,340}, {255,253,247,255});
            label("熬夜猜題", 465, 205, 23, green);
            const auto card = day.lastCramCard();
            const char* headline = card == campus::Day::CramCard::Miracle ? "整張考卷都是昨晚讀的！"
                                 : card == campus::Day::CramCard::Familiar ? "有翻到這題！"
                                 : "教授換題庫了。";
            label(headline, 465, 261, 28, ink);
            label(cardEffect, 465, 325, 21, green);
            panel(startButton, CheckCollisionPointRec(mouse, startButton) ? ink : green);
            centeredLabel("查看成績", startButton, 26, WHITE);
        }
        EndMode2D();
        EndDrawing();
    }
    UnloadFont(font);
    CloseWindow();
}
