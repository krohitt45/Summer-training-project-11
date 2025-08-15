#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <random>
#include <algorithm>

// Utility helpers
namespace util {
    static std::string repeat(char ch, std::size_t count) {
        return std::string(count, ch);
    }

    static std::string toLowerCopy(const std::string &input) {
        std::string lowered = input;
        std::transform(lowered.begin(), lowered.end(), lowered.begin(), [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
        return lowered;
    }
}

class User {
public:
    explicit User(const std::string &name) : name_(name) {}

    const std::string &getName() const {
        return name_;
    }

    const std::vector<std::string> &getMoodHistory() const {
        return moodHistory_;
    }

    void addMoodHistory(const std::string &currentMood) {
        moodHistory_.push_back(currentMood);
    }

private:
    std::string name_;
    std::vector<std::string> moodHistory_;
};

class QuoteProvider {
public:
    static std::string getRandomQuote() {
        static const std::vector<std::string> quotes = {
            "You are stronger than you think.",
            "Take it one step at a time.",
            "This too shall pass.",
            "Breathe. You're doing okay.",
            "It's okay to ask for help.",
            "You matter. Your feelings are valid.",
            "Progress, not perfection.",
            "Every day is a new beginning.",
            "You are capable of amazing things.",
            "Your mental health is a priority.",
            "Small steps lead to big changes.",
            "Be kind to yourself today.",
            "You are not alone in this journey.",
            "Self-care is not selfish.",
            "Your emotions are temporary visitors.",
            "Celebrate your small victories.",
            "You have the power to change your story.",
            "Rest when you need to, not when you're forced to.",
            "Your worth is not measured by your productivity.",
            "Tomorrow is a new opportunity to be better."
        };

        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<std::size_t> dist(0, quotes.size() - 1);
        return quotes[dist(gen)];
    }
};

class CalmActivity {
public:
    void breathingExercise() {
        std::cout << "\n=== Breathing Exercise ===\n";
        std::cout << "Would you like to do a breathing exercise? (yes/no)\n";

        std::string response;
        std::getline(std::cin, response);
        response = util::toLowerCopy(response);

        if (response == "yes" || response == "y") {
            std::cout << "Great! Let's choose a breathing technique:\n";
            std::cout << "1. 4-7-8 Breathing (Calming)\n";
            std::cout << "2. Box Breathing (Focus)\n";
            std::cout << "3. Deep Breathing (Relaxation)\n";

            std::string choice;
            std::getline(std::cin, choice);
            performBreathingExercise(choice);
        } else {
            std::cout << "No problem! Maybe later. Remember to take deep breaths throughout your day.\n";
        }
    }

private:
    void performBreathingExercise(const std::string &choice) {
        std::cout << "\nFind a comfortable position and let's begin...\n";

        if (choice == "1") {
            perform478Breathing();
        } else if (choice == "2") {
            performBoxBreathing();
        } else if (choice == "3") {
            performDeepBreathing();
        } else {
            std::cout << "Invalid choice. Let's do a simple deep breathing exercise.\n";
            performDeepBreathing();
        }

        std::cout << "\n✨ Great job! You should feel more relaxed now.\n";
        std::cout << "Remember to take breaks and breathe deeply throughout your day.\n";
    }

    void countdown(int seconds) {
        try {
            for (int i = seconds; i > 0; --i) {
                std::cout << i << "... ";
                std::cout.flush();
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            std::cout << "\n";
        } catch (...) {
            // No special handling needed in this console app context
        }
    }

    void perform478Breathing() {
        std::cout << "4-7-8 Breathing Technique:\n";
        std::cout << "Inhale through your nose for 4 seconds...\n";
        countdown(4);
        std::cout << "Hold your breath for 7 seconds...\n";
        countdown(7);
        std::cout << "Exhale through your mouth for 8 seconds...\n";
        countdown(8);
        std::cout << "Repeat this cycle 3 more times...\n";

        for (int i = 0; i < 3; ++i) {
            std::cout << "\nCycle " << (i + 2) << ":\n";
            std::cout << "Inhale for 4...\n";
            countdown(4);
            std::cout << "Hold for 7...\n";
            countdown(7);
            std::cout << "Exhale for 8...\n";
            countdown(8);
        }
    }

    void performBoxBreathing() {
        std::cout << "Box Breathing Technique:\n";
        std::cout << "Inhale for 4 seconds...\n";
        countdown(4);
        std::cout << "Hold for 4 seconds...\n";
        countdown(4);
        std::cout << "Exhale for 4 seconds...\n";
        countdown(4);
        std::cout << "Hold for 4 seconds...\n";
        countdown(4);
        std::cout << "Repeat this cycle 3 more times...\n";

        for (int i = 0; i < 3; ++i) {
            std::cout << "\nCycle " << (i + 2) << ":\n";
            std::cout << "Inhale for 4...\n";
            countdown(4);
            std::cout << "Hold for 4...\n";
            countdown(4);
            std::cout << "Exhale for 4...\n";
            countdown(4);
            std::cout << "Hold for 4...\n";
            countdown(4);
        }
    }

    void performDeepBreathing() {
        std::cout << "Deep Breathing Technique:\n";
        std::cout << "Inhale deeply through your nose for 4 seconds...\n";
        countdown(4);
        std::cout << "Exhale slowly through your mouth for 4 seconds...\n";
        countdown(4);
        std::cout << "Repeat this cycle 5 more times...\n";

        for (int i = 0; i < 5; ++i) {
            std::cout << "\nCycle " << (i + 2) << ":\n";
            std::cout << "Inhale for 4...\n";
            countdown(4);
            std::cout << "Exhale for 4...\n";
            countdown(4);
        }
    }
};

class MoodTracker {
public:
    void askMood(User &currentUser) {
        std::cout << "\n=== Mood Check-in ===\n";
        std::cout << "How are you feeling today, " << currentUser.getName() << "?\n";
        std::cout << "Choose your mood:\n";
        std::cout << "1. Happy 😊\n";
        std::cout << "2. Calm 😌\n";
        std::cout << "3. Anxious 😰\n";
        std::cout << "4. Sad 😢\n";
        std::cout << "5. Angry 😠\n";
        std::cout << "6. Tired 😴\n";
        std::cout << "7. Excited 🎉\n";
        std::cout << "8. Stressed 😤\n";

        std::string choice;
        std::getline(std::cin, choice);
        std::string currentMood = getMoodFromChoice(choice);

        if (!currentMood.empty()) {
            currentUser.addMoodHistory(currentMood);
            std::cout << "Your mood has been recorded: " << currentMood << "\n";
            provideMoodSpecificAdvice(currentMood);
        } else {
            std::cout << "Invalid choice. Recording default mood: Neutral\n";
            currentUser.addMoodHistory("Neutral");
        }

        std::string quote = QuoteProvider::getRandomQuote();
        std::cout << "\n💭 Here's a motivational quote for you: " << quote << "\n";
    }

private:
    static std::string getMoodFromChoice(const std::string &choice) {
        if (choice == "1") return "Happy 😊";
        if (choice == "2") return "Calm 😌";
        if (choice == "3") return "Anxious 😰";
        if (choice == "4") return "Sad 😢";
        if (choice == "5") return "Angry 😠";
        if (choice == "6") return "Tired 😴";
        if (choice == "7") return "Excited 🎉";
        if (choice == "8") return "Stressed 😤";
        return {};
    }

    static void provideMoodSpecificAdvice(const std::string &mood) {
        std::cout << "\n💡 Mood-specific advice:\n";
        if (mood == "Happy 😊") {
            std::cout << "Great! Keep spreading that positive energy!\n";
        } else if (mood == "Calm 😌") {
            std::cout << "Perfect! You're in a good state of mind.\n";
        } else if (mood == "Anxious 😰") {
            std::cout << "Try some deep breathing exercises. You're safe.\n";
        } else if (mood == "Sad 😢") {
            std::cout << "It's okay to feel this way. Be gentle with yourself.\n";
        } else if (mood == "Angry 😠") {
            std::cout << "Take a moment to breathe. Your feelings are valid.\n";
        } else if (mood == "Tired 😴") {
            std::cout << "Consider taking a short break or rest.\n";
        } else if (mood == "Excited 🎉") {
            std::cout << "Channel that energy into something positive!\n";
        } else if (mood == "Stressed 😤") {
            std::cout << "Let's work on some stress-relief techniques.\n";
        }
    }
};

class Assistant {
public:
    explicit Assistant(User &user) : user_(user) {}

    void start() {
        std::cout << "\n🌟 Welcome, " << user_.getName() << "! How can I assist you today?\n";
        moodTracker_.askMood(user_);
        calmActivity_.breathingExercise();
        suggestWellnessActivities();
        std::cout << "\n💝 Remember to take care of yourself and reach out if you need support.\n";
        std::cout << "You're doing great, " << user_.getName() << "! 🌟\n";
    }

    void moodHistory() {
        std::cout << "\n📊 Your Mood History:\n";
        if (user_.getMoodHistory().empty()) {
            std::cout << "No mood records yet. Start your wellness journey today!\n";
        } else {
            for (std::size_t i = 0; i < user_.getMoodHistory().size(); ++i) {
                const std::string &mood = user_.getMoodHistory().at(i);
                std::cout << "Day " << (i + 1) << ": " << mood << "\n";
            }
            provideMoodInsights();
        }
    }

private:
    void suggestWellnessActivities() {
        std::cout << "\n=== Wellness Activities ===\n";
        std::cout << "Would you like to explore some wellness activities? (yes/no)\n";
        std::string response;
        std::getline(std::cin, response);
        response = util::toLowerCopy(response);

        if (response == "yes" || response == "y") {
            std::cout << "Great! Here are some activities you can try:\n";
            std::cout << "1. Take a 5-minute walk\n";
            std::cout << "2. Listen to calming music\n";
            std::cout << "3. Practice gratitude (write 3 things you're thankful for)\n";
            std::cout << "4. Stretch exercises\n";
            std::cout << "5. Drink a glass of water\n";
            std::cout << "6. Call a friend or family member\n";
            std::cout << "\nWhich activity interests you? (1-6, or 'none')\n";
            std::string choice;
            std::getline(std::cin, choice);
            provideActivityDetails(choice);
        } else {
            std::cout << "No problem! Here's a motivational quote for you:\n";
            std::cout << "💭 " << QuoteProvider::getRandomQuote() << "\n";
        }
    }

    static void provideActivityDetails(const std::string &choice) {
        if (choice == "1") {
            std::cout << "\n🚶‍♀️ Walking Activity:\n";
            std::cout << "Take a gentle 5-minute walk around your space.\n";
            std::cout << "Focus on your surroundings and take deep breaths.\n";
            std::cout << "This can help clear your mind and boost your mood!\n";
        } else if (choice == "2") {
            std::cout << "\n🎵 Music Therapy:\n";
            std::cout << "Find a quiet space and listen to calming music.\n";
            std::cout << "Try nature sounds, classical music, or your favorite relaxing songs.\n";
            std::cout << "Music can have a powerful effect on our emotional state!\n";
        } else if (choice == "3") {
            std::cout << "\n🙏 Gratitude Practice:\n";
            std::cout << "Take a moment to write down 3 things you're grateful for today.\n";
            std::cout << "It could be something simple like a warm cup of tea or a kind message.\n";
            std::cout << "Gratitude helps shift our focus to positive aspects of life!\n";
        } else if (choice == "4") {
            std::cout << "\n🧘‍♀️ Stretching:\n";
            std::cout << "Do some gentle stretches for 5 minutes.\n";
            std::cout << "Focus on your neck, shoulders, and back.\n";
            std::cout << "Stretching releases tension and improves circulation!\n";
        } else if (choice == "5") {
            std::cout << "\n💧 Hydration:\n";
            std::cout << "Drink a glass of water slowly and mindfully.\n";
            std::cout << "Notice the temperature and taste.\n";
            std::cout << "Staying hydrated helps with mood and energy levels!\n";
        } else if (choice == "6") {
            std::cout << "\n📞 Social Connection:\n";
            std::cout << "Reach out to someone you care about.\n";
            std::cout << "A simple message or call can brighten both your days!\n";
            std::cout << "Social connections are vital for mental well-being!\n";
        } else {
            std::cout << "That's okay! Here's a motivational quote instead:\n";
            std::cout << "💭 " << QuoteProvider::getRandomQuote() << "\n";
        }
    }

    void provideMoodInsights() {
        std::cout << "\n📈 Mood Insights:\n";
        const std::size_t totalMoods = user_.getMoodHistory().size();
        if (totalMoods >= 3) {
            std::cout << "You've been tracking your mood for " << totalMoods << " sessions!\n";
            std::cout << "This shows great commitment to your mental well-being.\n";
            const std::string &recentMood = user_.getMoodHistory().back();
            if (recentMood.find("Happy") != std::string::npos ||
                recentMood.find("Calm") != std::string::npos ||
                recentMood.find("Excited") != std::string::npos) {
                std::cout << "Your recent mood looks positive! Keep up the great work!\n";
            } else if (recentMood.find("Anxious") != std::string::npos ||
                       recentMood.find("Stressed") != std::string::npos) {
                std::cout << "I notice you're feeling some stress. Remember, it's okay to ask for help.\n";
            }
        }
    }

    User &user_;
    CalmActivity calmActivity_;
    MoodTracker moodTracker_;
};

int main() {
    std::cout << "🌟 === MENTAL HEALTH STIMULATOR === 🌟\n";
    std::cout << "Your personal wellness companion\n";
    std::cout << "=====================================\n";

    std::cout << "\nEnter your name: ";
    std::string userName;
    std::getline(std::cin, userName);

    User currentUser(userName);
    Assistant assistant(currentUser);

    while (true) {
        std::cout << "\n" << util::repeat('=', 40) << "\n";
        std::cout << "🌟 CHECK-IN MENU 🌟\n";
        std::cout << util::repeat('=', 40) << "\n";
        std::cout << "1. 🚀 Start Wellness Session\n";
        std::cout << "2. 📊 View Mood History & Insights\n";
        std::cout << "3. 💡 Get Daily Motivation\n";
        std::cout << "4. 🧘‍♀️ Quick Breathing Exercise\n";
        std::cout << "5. 📝 About This App\n";
        std::cout << "6. 🚪 Exit\n";
        std::cout << util::repeat('=', 40) << "\n";

        std::cout << "Choose an option (1-6): ";
        std::string choice;
        std::getline(std::cin, choice);

        if (choice == "1") {
            std::cout << "\n" << util::repeat('=', 40) << "\n";
            assistant.start();
        } else if (choice == "2") {
            std::cout << "\n" << util::repeat('=', 40) << "\n";
            assistant.moodHistory();
        } else if (choice == "3") {
            std::cout << "\n" << util::repeat('=', 40) << "\n";
            std::cout << "💭 Daily Motivation:\n";
            std::cout << QuoteProvider::getRandomQuote() << "\n";
            std::cout << "\n💪 You've got this! Keep moving forward.\n";
        } else if (choice == "4") {
            std::cout << "\n" << util::repeat('=', 40) << "\n";
            std::cout << "" "🧘‍♀️ Quick Breathing Exercise" "\n";
            CalmActivity quickBreathing;
            quickBreathing.breathingExercise();
        } else if (choice == "5") {
            std::cout << "\n" << util::repeat('=', 40) << "\n";
            std::cout << "📱 About Mental Health Stimulator\n";
            std::cout << util::repeat('=', 40) << "\n";
            std::cout << "This app is designed to support your mental well-being through:\n";
            std::cout << "• Mood tracking and insights\n";
            std::cout << "• Guided breathing exercises\n";
            std::cout << "• Wellness activity suggestions\n";
            std::cout << "• Motivational quotes\n";
            std::cout << "• Personalized support\n";
            std::cout << "\nRemember: Your mental health matters! 💙\n";
        } else if (choice == "6") {
            std::cout << "\n" << util::repeat('=', 40) << "\n";
            std::cout << "🌟 Thank you for using Mental Health Stimulator! 🌟\n";
            std::cout << "Take care of yourself and remember:\n";
            std::cout << "• You are worthy of care and support\n";
            std::cout << "• It's okay to not be okay\n";
            std::cout << "• Reach out when you need help\n";
            std::cout << "• You're doing great! 💪\n";
            std::cout << util::repeat('=', 40) << "\n";
            std::cout << "Goodbye, " << userName << "! See you soon! 👋\n";
            break;
        } else {
            std::cout << "❌ Invalid choice, please try again.\n";
            std::cout << "Enter a number between 1 and 6.\n";
        }

        if (choice != "6") {
            std::cout << "\n" << util::repeat('-', 40) << "\n";
            std::cout << "Press Enter to continue to main menu...";
            std::string pause;
            std::getline(std::cin, pause);
        }
    }

    return 0;
}
