
#include "SpellingVariations.h"

#include <cctype>
#include <utility>

using namespace std;


// Constructor

SpellingVariations::SpellingVariations()
{
    // TYPE 1: Repeated letters
    addVariation("ezzay", "ezay");
    addVariation("ezzai", "ezay");
    addVariation("ezzaay", "ezay");
    addVariation("shookran", "shokran");

    // TYPE 2: Different vowel spelling
    addVariation("bukra", "bokra");
    addVariation("bokrah", "bokra");
    addVariation("bukrah", "bokra");

    // TYPE 3: Missing vowels
    addVariation("3lshan", "3ashan");
    addVariation("3shan", "3ashan");
    addVariation("m3lesh", "ma3lesh");
    addVariation("m3lsh", "ma3lesh");

    // TYPE 4: Different transliteration
    addVariation("shukran", "shokran");
    addVariation("shokrn", "shokran");
    addVariation("salaam", "salam");

    // TYPE 5: Shortened spelling
    addVariation("3ayz", "3ayez");
    addVariation("3ayzen", "3ayzeen");
    addVariation("msh", "mesh");
    addVariation("mshy", "mashy");
}
// Convert word to lowercase
string SpellingVariations::normalize(const string& word) const
{
    string result = word;

    for (int i = 0; i < result.length(); i++)
    {
        result[i] = tolower(static_cast<unsigned char>(result[i]));
    }

    return result;
}


// Add one variation
void SpellingVariations::addVariation(
    const string& alternative,
    const string& preferred)
{
    variations.push_back(
        make_pair(normalize(alternative), normalize(preferred))
        );
}


// Find preferred spelling
string SpellingVariations::getPreferredSpelling(
    const string& word) const
{
    string normalizedWord = normalize(word);

    for (int i = 0; i < variations.size(); i++)
    {
        if (variations[i].first == normalizedWord)
        {
            return variations[i].second;
        }
    }

    return "";
}


// Check if word is a variation
bool SpellingVariations::isVariation(const string& word) const
{
    return getPreferredSpelling(word) != "";
}
