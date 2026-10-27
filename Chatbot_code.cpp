#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;
using namespace std::chrono_literals;

// Enum for Emotion Types
enum class EmotionType { POSITIVE, NEGATIVE, NEUTRAL, UNKNOWN };

map<string, EmotionType> emotionMap = {
    {"happy", EmotionType::POSITIVE}, {"great", EmotionType::POSITIVE}, {"good", EmotionType::POSITIVE},
    {"sad", EmotionType::NEGATIVE}, {"lonely", EmotionType::NEGATIVE}, {"heartbroken", EmotionType::NEGATIVE}, {"depressed", EmotionType::NEGATIVE},
    {"stressed", EmotionType::NEUTRAL}, {"anxious", EmotionType::NEUTRAL}, {"overwhelmed", EmotionType::NEUTRAL}, {"nervous", EmotionType::NEUTRAL},
    {"tired", EmotionType::NEUTRAL}, {"exhausted", EmotionType::NEUTRAL}, {"unfocused", EmotionType::NEUTRAL}, {"distracted", EmotionType::NEUTRAL}
};

string toLower(const string& str) {
    string lower = str;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

EmotionType classifyEmotion(const string& input) {
    string lowered = toLower(input);
    for (const auto& [keyword, type] : emotionMap) {
        if (lowered.find(keyword) != string::npos) {
            return type;
        }
    }
    return EmotionType::UNKNOWN;
}

class RelaxationTechnique {
public:
    virtual void execute(int duration) const = 0;
    virtual string name() const = 0;
    virtual ~RelaxationTechnique() {}
};

class BreathingExercise : public RelaxationTechnique {
public:
    void execute(int duration) const override {
        cout << "\n-- Let's start a guided breathing session. --\n";
        int rounds = duration / 10; // Approximate number of breath cycles
        for (int i = 0; i < rounds; ++i) {
            cout << "\n* Breathe in..." << flush;
            this_thread::sleep_for(3s);
            cout << "\n* Hold it..." << flush;
            this_thread::sleep_for(2s);
            cout << "\n* And breathe out..." << flush;
            this_thread::sleep_for(3s);
            cout << "\n* Feel the tension leaving your body.\n";
        }
    }

    string name() const override {
        return "Breathing Exercise";
    }
};

class Meditation : public RelaxationTechnique {
public:
    void execute(int duration) const override {
        cout << "\n-- Find a quiet place. Close your eyes and focus on your breath. --\n";
        this_thread::sleep_for(3s);
        cout << "Imagine a peaceful place... let your mind rest there.\n";
        this_thread::sleep_for(chrono::seconds(duration));
    }

    string name() const override {
        return "Meditation";
    }
};

class MusicTherapy : public RelaxationTechnique {
public:
    void execute(int duration) const override {
        cout << "\n-- Imagine soft music playing in the background... --\n";
        cout << "Close your eyes and sway gently with the rhythm.\n";
        this_thread::sleep_for(chrono::seconds(duration));
    }

    string name() const override {
        return "Music Therapy";
    }
};

class TechniqueFactory {
public:
    static RelaxationTechnique* getTechnique(EmotionType type) {
        switch (type) {
            case EmotionType::POSITIVE:
                return nullptr;
            case EmotionType::NEGATIVE:
                return new MusicTherapy();
            case EmotionType::NEUTRAL:
                return new BreathingExercise();
            default:
                return new BreathingExercise();
        }
    }
};

class User {
private:
    string name;
    string emotion;

public:
    User(string name) : name(name) {}

    void setEmotion(const string& e) { emotion = e; }
    string getEmotion() const { return emotion; }
    string getName() const { return name; }

    void saveToFile(ofstream& file) const {
        file << name << "," << emotion << "\n";
    }

    void saveVibeToFile(ofstream& vibeFile) const {
        EmotionType type = classifyEmotion(emotion);
        string vibe;
        switch (type) {
            case EmotionType::POSITIVE: vibe = "positive"; break;
            case EmotionType::NEGATIVE: vibe = "negative"; break;
            case EmotionType::NEUTRAL:  vibe = "neutral"; break;
            default: vibe = "unknown";
        }
        vibeFile << name << " ~ Emotion: " << emotion << ", Vibe: " << vibe << "\n";
    }
};

class Chatbot {
private:
    RelaxationTechnique* technique;

public:
    Chatbot() : technique(nullptr) {}

    void setTechnique(RelaxationTechnique* newTech) {
        if (technique) delete technique;
        technique = newTech;
    }

    void offerRelaxation(const User& user) const {
        if (technique) {
            cout << "\n>> Based on your feelings, I recommend: " << technique->name() << "\n";
            cout << "\nWould you like to start this relaxation session now? (yes/no): ";
            string choice;
            getline(cin, choice);
            if (toLower(choice) == "yes") {
                int minutes = 1;
                cout << "\nHow long would you like the session to be? (in minutes, e.g., 1, 2, 5): ";
                string durationInput;
                getline(cin, durationInput);
                try {
                    minutes = stoi(durationInput);
                } catch (...) {
                    minutes = 1;
                }
                technique->execute(minutes * 60); // convert to seconds
            } else {
                cout << "\nOkay. Take care and try it when you're ready!\n";
            }
        } else {
            cout << "\nYou're in a good mood! Keep up the positivity!\n";
        }
    }

    ~Chatbot() {
        if (technique) delete technique;
    }
};

int main() {
    Chatbot bot;
    string userName, userEmotion;

    cout << "\nWould you like to clear saved data? (yes/no): ";
    string clear;
    getline(cin, clear);
    if (toLower(clear) == "yes") {
        ofstream("user_data.txt").close();
        ofstream("user_vibes.txt").close();
        cout << "Data cleared.\n";
    }

    ofstream file("user_data.txt", ios::app);
    ofstream vibeFile("user_vibes.txt", ios::app);

    while (true) {
        cout << "\nEnter your name (or type 'exit' to quit): ";
        getline(cin, userName);
        if (toLower(userName) == "exit") break;

        User user(userName);

        cout << "\nHi " << userName << "! Tell me, how are you feeling today?\nEnter emotion: ";
        getline(cin, userEmotion);

        user.setEmotion(userEmotion);
        EmotionType type = classifyEmotion(userEmotion);

        bot.setTechnique(TechniqueFactory::getTechnique(type));
        bot.offerRelaxation(user);

        user.saveToFile(file);
        user.saveVibeToFile(vibeFile);

        cout << "\nWould you like to talk again? (yes/no): ";
        string cont;
        getline(cin, cont);
        if (toLower(cont) != "yes") break;
    }

    file.close();
    vibeFile.close();

    cout << "\nSummary of emotions and vibes recorded:\n";
    ifstream inFile("user_vibes.txt");
    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();

    cout << "\nThanks for spending time with me. Wishing you peace and relaxation!\n";
    return 0;
}
