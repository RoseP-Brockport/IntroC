#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "inventory.h"
#include "crafting.h"
#include "autocraft.h"
#include "parser.h"
#include "recipes.h"




/*
PHASE 3 - THE CRAFTING TABLE

Complete the command-line application.

- Create an inventory and print the initial banner.
- Use getchar() to collect one complete command line at a time.
- Pass command lines to the instructor-provided parse_command().
- Execute each supported command, including the required output messages.
- Use a switch statement to handle the parsed command type.
- Continue until a quit command or EOF; support an EOF without a final newline.
- Free all inventory memory before printing the goodbye message and exiting.

The optional autocraft command can call autocraft_item() without any
special compilation flags. Its default stub returns 0 until the
extra-credit functionality has been implemented.

You may design your own additional functions to organize this program.
*/

Command* read_line(){
    printf("Input command: \n");
    char line[BUFFER_SIZE];
    int i = 0;
    while(i < BUFFER_SIZE-1){
        line[i] = getchar();
        if(strcmp(line[i], "\n") == 0 || strcmp(line[i], EOF) == 0){
            break;
        }
        i++;
    }
    line[i+1] = "\0";
    Command* cmd;
    int succ = parse_command(line, cmd);
    if(succ == 1){
        return cmd;
    }
    else{
        printf("Invalid\n");
        return NULL;
    }
}
int main(void) {
    // TODO: Phase 3

    Inventory* inv = inventory_create();
    while(1){
        Command* cmd = read_line();
        switch(cmd->cmd){
            case 0:
                // gather
                inventory_add(inv, cmd->item, cmd->quantity);

            case 1:
                // use
                inventory_consume(inv, cmd->item, cmd->quantity);

            case 2: 
                // find
                inventory_find(inv, cmd->item);

            case 3:
                // inventory

            case 4:
                // discard
                inventory_remove(inv, cmd->item);

            case 5:
                // craft
                craft_item(inv, cmd->item);

            case 6:
                // stats
                inventory_print(inv);

            case 7:
                // quit
                break;

            case 8:
                // autocraft
                continue;
            case 9:
                // invalid
                printf("invalid command\n");
                continue;


        }
    }
    

    

    
    return 0;
}
