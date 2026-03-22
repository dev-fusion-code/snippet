#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define VERSION "1.0.0"
#define MAX_LINE 1024
#define SNIPPETS_FILE "snippets.txt"
#define TEMP_FILE "snippets.tmp"

static int split_line(const char *line,char *text,size_t tsize,char *tag,size_t gsize)
{
    const char *sep=strstr(line,"||");
    if(sep)
    {
        size_t tlen=(size_t)(sep-line);
        if(tlen>=tsize) tlen=tsize-1;
        strncpy(text,line,tlen);
        text[tlen]='\0';
        strncpy(tag,sep+2,gsize-1);
        tag[gsize-1]='\0';
        tag[strcspn(tag,"\n")]='\0';
        return 1;
    }
    else
    {
        strncpy(text,line,tsize-1);
        text[tsize-1]='\0';
        text[strcspn(text,"\n")]='\0';
        tag[0]='\0';
        return 0;
    }
}

void snippet_save(const char *text)
{
    if(strlen(text)==0)
    {
        printf("Error: cannot save empty snippet.\n");
        return;
    }
    if(strstr(text,"||"))
    {
        printf("Error: snippet cannot contain \"||\" (reserved delimiter).\n");
        return;
    }
    FILE *f=fopen(SNIPPETS_FILE,"a");
    if(!f)
    {
        perror("fopen");
        exit(1);
    }
    fprintf(f,"%s\n",text);
    fclose(f);
    printf("Saved: %s\n",text);
}

void snippet_list()
{
    FILE *f=fopen(SNIPPETS_FILE,"r");
    if(!f)
    {
        printf("No snippets saved yet.\n");
        return;
    }
    char line[MAX_LINE],text[MAX_LINE],tag[MAX_LINE];
    int i=1;
    while(fgets(line,sizeof(line),f))
    {
        if(split_line(line,text,sizeof(text),tag,sizeof(tag)))
            printf("%d: [%s] %s\n",i,tag,text);
        else
            printf("%d: %s\n",i,text);
        i++;
    }
    fclose(f);
    if(i==1)
        printf("No snippets saved yet.\n");
}

void snippet_delete(int index)
{
    if(index<=0)
    {
        printf("Error: index must be a positive number.\n");
        return;
    }
    FILE *f=fopen(SNIPPETS_FILE,"r");
    if(!f)
    {
        perror("fopen");
        exit(1);
    }
    FILE *tmp=fopen(TEMP_FILE,"w");
    if(!tmp)
    {
        perror("fopen");
        fclose(f);
        exit(1);
    }
    char line[MAX_LINE];
    int i=1,found=0;
    while(fgets(line,sizeof(line),f))
    {
        if(i==index)
            found=1;
        else
            fputs(line,tmp);
        i++;
    }
    fclose(f);
    fclose(tmp);
    if(!found)
    {
        remove(TEMP_FILE);
        printf("Error: index %d out of range.\n",index);
        return;
    }
    remove(SNIPPETS_FILE);
    rename(TEMP_FILE,SNIPPETS_FILE);
    printf("Deleted snippet %d.\n",index);
}

void snippet_search(const char *keyword)
{
    FILE *f=fopen(SNIPPETS_FILE,"r");
    if(!f)
    {
        printf("No snippets saved yet.\n");
        return;
    }
    char line[MAX_LINE],text[MAX_LINE],tag[MAX_LINE];
    int i=1,matches=0;
    while(fgets(line,sizeof(line),f))
    {
        split_line(line,text,sizeof(text),tag,sizeof(tag));
        if(strstr(text,keyword)||strstr(tag,keyword))
        {
            if(tag[0])
                printf("%d: [%s] %s\n",i,tag,text);
            else
                printf("%d: %s\n",i,text);
            matches++;
        }
        i++;
    }
    fclose(f);
    if(matches==0)
        printf("No snippets matching \"%s\".\n",keyword);
    else
        printf("Found %d match(es).\n",matches);
}

void snippet_tag(int index,const char *newtag)
{
    if(index<=0)
    {
        printf("Error: index must be a positive number.\n");
        return;
    }
    if(strstr(newtag,"||"))
    {
        printf("Error: tag cannot contain \"||\" (reserved delimiter).\n");
        return;
    }
    FILE *f=fopen(SNIPPETS_FILE,"r");
    if(!f)
    {
        perror("fopen");
        exit(1);
    }
    FILE *tmp=fopen(TEMP_FILE,"w");
    if(!tmp)
    {
        perror("fopen");
        fclose(f);
        exit(1);
    }
    char line[MAX_LINE],text[MAX_LINE],tag[MAX_LINE];
    int i=1,found=0;
    while(fgets(line,sizeof(line),f))
    {
        if(i==index)
        {
            found=1;
            split_line(line,text,sizeof(text),tag,sizeof(tag));
            fprintf(tmp,"%s||%s\n",text,newtag);
        }
        else
        {
            fputs(line,tmp);
        }
        i++;
    }
    fclose(f);
    fclose(tmp);
    if(!found)
    {
        remove(TEMP_FILE);
        printf("Error: index %d out of range.\n",index);
        return;
    }
    remove(SNIPPETS_FILE);
    rename(TEMP_FILE,SNIPPETS_FILE);
    printf("Tagged snippet %d with \"%s\".\n",index,newtag);
}

void snippet_export(const char *filename)
{
    FILE *check=fopen(filename,"r");
    if(check)
    {
        fclose(check);
        printf("Error: \"%s\" already exists. Delete it first or use a different name.\n",filename);
        return;
    }
    FILE *src=fopen(SNIPPETS_FILE,"r");
    if(!src)
    {
        printf("No snippets to export.\n");
        return;
    }
    FILE *dst=fopen(filename,"w");
    if(!dst)
    {
        perror("fopen");
        fclose(src);
        exit(1);
    }
    char line[MAX_LINE];
    int count=0;
    while(fgets(line,sizeof(line),src))
    {
        fputs(line,dst);
        count++;
    }
    fclose(src);
    fclose(dst);
    printf("Exported %d snippet(s) to %s.\n",count,filename);
}

void snippet_import(const char *filename)
{
    FILE *src=fopen(filename,"r");
    if(!src)
    {
        printf("Error: cannot open \"%s\".\n",filename);
        return;
    }
    FILE *dst=fopen(SNIPPETS_FILE,"a");
    if(!dst)
    {
        perror("fopen");
        fclose(src);
        exit(1);
    }
    char line[MAX_LINE];
    int count=0;
    while(fgets(line,sizeof(line),src))
    {
        fputs(line,dst);
        count++;
    }
    fclose(src);
    fclose(dst);
    printf("Imported %d snippet(s) from %s.\n",count,filename);
}

void snippet_flush()
{
    FILE *f=fopen(SNIPPETS_FILE,"r");
    if(!f)
    {
        printf("Nothing to clear.\n");
        return;
    }
    fclose(f);
    remove(SNIPPETS_FILE);
    printf("All snippets cleared.\n");
}

void snippet_credits()
{
    printf("snippet %s\n",VERSION);
    printf("A terminal snippet manager\n\n");
    printf("Built by dev-fusion-code\n");
    printf("https://github.com/dev-fusion-code/snippet\n");
}

void snippet_help()
{
    printf("snippet - a terminal snippet manager\n\n");
    printf("Usage: snippet <command> [args]\n\n");
    printf("Commands:\n");
    printf("  save   \"text\"          Save a new snippet\n");
    printf("  list                   List all snippets\n");
    printf("  delete <index>         Delete snippet at index\n");
    printf("  search \"keyword\"       Search snippets\n");
    printf("  tag    <index> \"tag\"   Tag a snippet\n");
    printf("  export <filename>      Export snippets to file\n");
    printf("  import <filename>      Import snippets from file\n");
    printf("  flush                  Clear all snippets\n");
    printf("  credits                Show credits\n");
    printf("  help                   Show this help message\n");
}

int main(int argc,char *argv[])
{
    if(argc<2)
    {
        snippet_help();
        return 1;
    }
    if(strcmp(argv[1],"help")==0||strcmp(argv[1],"--help")==0||strcmp(argv[1],"-h")==0)
    {
        snippet_help();
        return 0;
    }
    if(strcmp(argv[1],"version")==0||strcmp(argv[1],"--version")==0||strcmp(argv[1],"-v")==0)
    {
        printf("snippet %s\n",VERSION);
        return 0;
    }
    if(strcmp(argv[1],"credits")==0)
    {
        snippet_credits();
        return 0;
    }
    if(strcmp(argv[1],"flush")==0)
    {
        snippet_flush();
    }
    else if(strcmp(argv[1],"save")==0)
    {
        if(argc<3){printf("Usage: snippet save \"text\"\n");return 1;}
        snippet_save(argv[2]);
    }
    else if(strcmp(argv[1],"list")==0)
    {
        snippet_list();
    }
    else if(strcmp(argv[1],"delete")==0)
    {
        if(argc<3){printf("Usage: snippet delete <index>\n");return 1;}
        snippet_delete(atoi(argv[2]));
    }
    else if(strcmp(argv[1],"search")==0)
    {
        if(argc<3){printf("Usage: snippet search \"keyword\"\n");return 1;}
        snippet_search(argv[2]);
    }
    else if(strcmp(argv[1],"tag")==0)
    {
        if(argc<4){printf("Usage: snippet tag <index> \"tag\"\n");return 1;}
        snippet_tag(atoi(argv[2]),argv[3]);
    }
    else if(strcmp(argv[1],"export")==0)
    {
        if(argc<3){printf("Usage: snippet export <filename>\n");return 1;}
        snippet_export(argv[2]);
    }
    else if(strcmp(argv[1],"import")==0)
    {
        if(argc<3){printf("Usage: snippet import <filename>\n");return 1;}
        snippet_import(argv[2]);
    }
    else
    {
        printf("Unknown command: %s\n",argv[1]);
        return 1;
    }
    return 0;
}
