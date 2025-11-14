Inverted Search Project

1. Introduction
The Inverted Search project is designed to enable fast full-text searching across multiple text documents.
It helps identify which files contain a specific word and how many times that word appears in each file.
The project uses a hash table and linked lists to efficiently organize and access words from various files.
It consists of several modules, each handling a specific function: validate.c, create.c, search.c, display.c, save.c, and update.c.

2. Module Descriptions

2.1 validate.c – File Validation
This module checks the validity of all input files provided through the command line.
Steps:
• Verify that the user has entered at least one file name as a command-line argument. 
  If not, display a usage message and return FAILURE.
• Loop through each provided file name:
  - Check if the file has a .txt extension. If not, skip it and display a warning.
  - Try to open the file in read mode. If the file cannot be opened, print an error and continue.
  - Check if the file is empty using fseek() and ftell(). If empty, skip the file and show a warning.
• For each valid file:
  - Create a new linked list node.
  - Store the file name inside the node and link it to the list.
• After checking all files:
  - If no valid files were found, print “No valid files found.” and return FAILURE.
  - Otherwise, return SUCCESS.

2.2 create.c – Database Creation
This module builds the inverted index (database) from all valid text files.
Steps:
• Accept the hash table and the linked list of valid files as inputs.
• For each file in the list:
  - Open the file in read mode. If it cannot be opened, print an error and move to the next file.
  - Read each word from the file using fscanf().
  - Convert each word to lowercase for consistency.
  - Skip empty words.
  - Compute the hash index for the word to determine its bucket position.
  - Check if the corresponding bucket in the hash table is empty:
    - If empty: Create a main node for the new word and a sub-node for the file name, then link them.
    - If not empty: Traverse the main nodes in that bucket.
      - If the word already exists, check if the file name already exists in the sub-node list.
        - If yes, increment the word count.
        - If not, create a new sub-node for that file.
      - If the word does not exist, create a new main node and link it at the end.
• After processing all words from all files, close the files.
• Finally, print “Database created successfully…”

2.3 search.c – Word Search
This module allows the user to search for a specific word in the database.
Steps:
• Ask the user to enter a word to search.
• Convert the entered word to lowercase.
• Compute its hash index using the hash function.
• Check the corresponding bucket in the hash table:
  - If it is empty, print “Word not found.”
  - Otherwise, traverse all main nodes in that bucket:
    - If a match is found, display the word, number of files containing it, and the word count per file.
    - If no match is found, print “Word not found in any file.”

2.4 display.c – Database Display
This module neatly displays the contents of the entire hash table.
Steps:
• Print a heading indicating the start of the database display.
• Traverse through all indexes of the hash table (from 0 to SIZE−1):
  - If the index is empty, skip it.
  - Otherwise, print the index number once and display all words in that index with file details.
• After displaying all indexes, print a closing line to indicate the end of the table.

2.5 save.c – Saving the Database
This module saves the current database to a user-specified text file.
Steps:
• Prompt the user to enter a file name to save the database.
• Validate the entered file name.
• Open the file in write mode; if it fails, display an error and stop.
• Loop through all indexes of the hash table:
  - For each main node (word), write hash index, word, file count, and file info.
• Close the file once all data is written.
• Print “Database saved successfully.”

2.6 update.c – Updating the Database
This module updates the hash table using data stored in a previously saved text file.
Steps:
• Open the saved file in read mode. If it fails, print an error and exit.
• Print a message indicating that the update process has started.
• Read the file line by line:
  - Only process lines that start with #, as they contain valid database data.
  - Each valid line contains: hash index, word, file count, and pairs of file names with word counts.
• Split each line using ';' to extract data fields.
• For each record, identify the correct hash index and insert the word and its file details.
• After processing, close the file.
• Print “Database updated successfully.”
