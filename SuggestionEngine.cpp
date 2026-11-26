
#include "SuggestionEngine.h"

#include <algorithm>
#include <cmath>

using namespace std;


// Constructor
SuggestionEngine::SuggestionEngine(DictionaryManager& dictionary)
    : dictionaryManager(dictionary)
{
}


// Calculate Levenshtein Distance
int SuggestionEngine::calculateEditDistance(
    const string& word1,
    const string& word2
    ) const
{
    int rows = word1.length() + 1;
    int columns = word2.length() + 1;

    vector<vector<int>> distance(rows, vector<int>(columns));

    // Initial values.
    for (int i = 0; i < rows; i++)
    {
        distance[i][0] = i;
    }

    for (int j = 0; j < columns; j++)
    {
        distance[0][j] = j;
    }

    // Fill the distance table.
    for (int i = 1; i < rows; i++)
    {
        for (int j = 1; j < columns; j++)
        {
            int cost;

            if (word1[i - 1] == word2[j - 1])
            {
                cost = 0;
            }
            else
            {
                cost = 1;
            }

            int deletion = distance[i - 1][j] + 1;
            int insertion = distance[i][j - 1] + 1;
            int substitution = distance[i - 1][j - 1] + cost;

            distance[i][j] = min(
                deletion,
                min(insertion, substitution)
                );
        }
    }

    return distance[rows - 1][columns - 1];
}


// Generate spelling suggestions
vector<Suggestion> SuggestionEngine::getSuggestions(
    const string& word
    ) const
{
    vector<Suggestion> suggestions;

    // Do not suggest a word that is already correct.
    if (dictionaryManager.findWord(word) != nullptr)
    {
        return suggestions;
    }

    vector<WordEntry> dictionaryWords =
        dictionaryManager.getDictionary().getAllWords();

    int maximumAllowedDistance;

    if (word.length() <= 3)
    {
        maximumAllowedDistance = 1;
    }
    else if (word.length() <= 7)
    {
        maximumAllowedDistance = 2;
    }
    else
    {
        maximumAllowedDistance = 3;
    }

    // Compare the input with every dictionary word.
    for (int i = 0; i < dictionaryWords.size(); i++)
    {
        int distance = calculateEditDistance(
            word,
            dictionaryWords[i].word
            );

        // Ignore words that are too different.
        if (distance <= maximumAllowedDistance)
        {
            Suggestion suggestion;

            suggestion.word = dictionaryWords[i].word;
            suggestion.frequency = dictionaryWords[i].frequency;
            suggestion.editDistance = distance;

            // Similarity is more important than frequency.
            suggestion.score =
                (1.0 / (1.0 + distance)) * 100.0
                + log10(dictionaryWords[i].frequency + 1);

            suggestions.push_back(suggestion);
        }
    }

    // Sort suggestions by score, highest first.
    for (int i = 0; i < suggestions.size(); i++)
    {
        for (int j = i + 1; j < suggestions.size(); j++)
        {
            if (suggestions[j].score > suggestions[i].score)
            {
                Suggestion temporary = suggestions[i];
                suggestions[i] = suggestions[j];
                suggestions[j] = temporary;
            }
        }
    }

    // Keep only the best 3 suggestions.
    if (suggestions.size() > 3)
    {
        suggestions.resize(3);
    }

    return suggestions;
}
