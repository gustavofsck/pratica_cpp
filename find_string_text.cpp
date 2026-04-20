/*
 * Heres a small function i made to search for strings within strings
 * i do not recommend actually using this anywhere as it is very innefficent.
 * and it was made just for exercising and fun
 *
 * i also made small example on how one could use this
 *
 * the code was commented to explain on more detail how everything is working
 */

#include <string>
#include <cstring>
#include <vector>

#include <utility>
#include <iostream>

#define FIND_INDICES_MIN_STR_SIZE 0

// function to find the starting and ending indices of a string within a string
// it returns a pair, the first of the pair is the indice where the string to be found starts (its starting pos.)
// the second of the pair is the ending indice of the string to be found (its ending pos.)
inline std::pair<long int , long int> find_indices(const unsigned int positon_to_start_search , const std::string& str , const std::string& str2)
{
    
    const unsigned int length_of_str = str.length(); // length of the main string
    const unsigned int length_of_str2 = str2.length(); // length of the string to find
    
    if(length_of_str < FIND_INDICES_MIN_STR_SIZE || length_of_str2 < FIND_INDICES_MIN_STR_SIZE)
    {
        std::cout << "ERROR: All strings must have a size > 0" << std::endl;
        return std::make_pair(0 , 0);        
    }
    
    unsigned int start_pos = positon_to_start_search;
    unsigned int position_of_the_first_char = 0;

    std::string temp_str;
    
    while(start_pos < length_of_str)
    {
        for(long int i = start_pos; i < length_of_str; i++)
        {

            position_of_the_first_char = start_pos;
            
            // construct a temp string char by char until it has the size of length_of_str2
            temp_str.push_back(str[i]);
            
            /* if the length of temp string is less than the length of str2 (the string to be found)
             * then skip the code bellow and loop again until it has enough chars 
             */
             
             // if our temp string is smaller than length_of_str2 then skip to the next iteration
            if(temp_str.length() < length_of_str2)
            {
                continue;
            }
            
            /* if temp_str is different than str2 (the string to be found) then clear temp_str,
             * break this loop and try again until successfull
             */
             
            if(temp_str != str2)
            {
                temp_str.clear();
                break;
            }
            
            /* if the above if didnt trigger, it means that temp_str is equal to str2 (the string to be found)
             * so then we return a pair of unsigned ints, the first being the position of the start of str2
             * and the second being the position of the end of str2 in the main string (str)
             */
            
            return std::make_pair(position_of_the_first_char , i);
                
        }
        start_pos++;
    }
    
    //std::cout << "ERROR: failed to find the postion of: '" << str2 << "' Within the mother string" << std::endl;
    return std::make_pair(-1 , -1);
}

/* EXAMPLE ON HOW ONE COULD USE THIS */
int main()
{
	// we create a string called sample_text, it is the string in which we want to search for any recurring words
	const std::string sample_text("This is a sample text. A sample text is a text that is commonly used for testing, "
								  "these tests often revolve around software, more specifcally software with a big focus on text, " 
								  "these programs include, but are not limited to: websites, text editors, " 
								  "IDEs (Integrated Development Enviroment) and e-books");
	
	// here we create another string, we call it string_to_find, and it contains the sequency of charcters
	// that we want to look for in sample_text
	const std::string string_to_find("text");

	// here we create a vector to store each occurrence of string_to_find in sample_text
	std::vector<std::pair<unsigned int , unsigned int>> vector_of_occurences;


	// here we create a pair and assing it the results of find_indices, which should contain
	// the indicies of the beggining and end of the string string_to_find within sample_text
	std::pair<long int , long int> result = find_indices(0, sample_text, string_to_find);

	// if result.first (and therefore result.second) are not -1
	// (meaning find_indices was able to find one instance of string_to_find within sample_text)
	// then emplace back result into vector_of_occurences
	// and start iterating to find more instances of string_to_find within sample_text
	// until we find all of them
	if(result.first > -1)
	{
		vector_of_occurences.emplace_back(result);

		// start looping through sample_text to find more instances of string_to_find within sample_text
		for(size_t i = 0; i < sample_text.size(); i++)
		{
			// create a second pair, called result_2, and append to it the result
			// of find_indices, but this time, telling find_indices to start searching
			// from result.second, meaning to start looking from the END of the last found string
			std::pair<long int, long int> result_2 = find_indices(result.second, sample_text, string_to_find);

			// if find_indices successfully found another instance of string_to_find in sample_text
			// then emplace back in vector_of_occurences result_2, result_2 containing the indicies
			// of this newly found string
			if(result_2.first > -1)
			{
				vector_of_occurences.emplace_back(result_2);
				result = result_2;
				continue;
			}
		}

		// print how many occurences of the word we were looking for were found
		std::cout << "The word: " << string_to_find << " was found: " << vector_of_occurences.size() << " times" << std::endl;
	}
	return 0;
}
