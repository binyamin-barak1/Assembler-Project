#ifndef LABELS_H
#define LABELS_H

/* Validates a label name and extracts labels from code lines */
/* Checks if the label name is valid (ensures it's not a reserved keyword) */
int labels_validate_name(const char *name);

/* Checks for a label at the start of a line and extracts it.
   line: the string containing the line (modified to remove the label if found)
   label_out: buffer to store the label name (if found)
   Returns: 1 if a valid label is found (saved in label_out),
            0 if no label is present at the start of the line,
           -1 if a label exists but its name is invalid (and an error is printed).
*/
int labels_extract(char *line, char *label_out);

#endif
