#include "base/baseCore.h"
#include "base/baseMemory.h"
#include "base/baseStrings.h"
#include "base/baseThreads.h"
#include "os/core/osCore.h"

#include "bssBuiltins.h"
#include "bssInterp.h"

BSS_BUILTIN_FUNCTION_DEF(Print)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        ArenaTemp temp = baseTempBegin(&scopeArena, 1);
        {
            BssAstExpr *arg = expr->call.args.first;
            BssValue *argValue = bssInterpreterInterpExpr(interp, temp.arena, arg);
            if (argValue != BSS_VALUE_ZERO)
            {
                basePrintf("%S", Str8FromBssValue(temp.arena, argValue));
            }
        }
        baseTempEnd(temp);
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'print' requires one arguement");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Run)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *arg = expr->call.args.first;
        BssValue *argValue = bssInterpreterInterpExpr(interp, scopeArena, arg);
        if (argValue != BSS_VALUE_ZERO &&
            argValue->kind == BSS_VALUE_STRING)
        {
            ArenaTemp temp = baseTempBegin(&interp->arena, 1);
            {
                str8 command = argValue->str; //Str8PushPrintf( temp.arena, "cmd.exe /q /k \"@echo off && %S\"", argValue->str);

                OSPipe stdoutPipe = OSPipeOpen();
                OSPipe stderrPipe = OSPipeOpen();

                OSProcessOpenInfo processInfo = 
                {
                    .app = command,
                    .env = null,
                    .out = {.kind = OS_STDIO_PIPE, .handle = stdoutPipe.write},
                    .err = {.kind = OS_STDIO_MERGE},
                };

                OSHandle procHandle = OSProcessOpenShell(temp.arena, processInfo);
                
                OSPipeCloseWrite(stdoutPipe);
                OSPipeCloseWrite(stderrPipe);

                U8Array stdoutContent = OSFileReadAll(temp.arena, stdoutPipe.read);
                U8Array stderrContent = OSFileReadAll(temp.arena, stderrPipe.read);


                Str8List outStrList = {0};
                Str8List errStrList = {0};
                if (BASE_ANY(stdoutContent))
                {
                    Str8ListPushLast(temp.arena, &outStrList, baseStr8(stdoutContent.data, stdoutContent.len));
                }

                if (BASE_ANY(stderrContent))
                {
                    Str8ListPushLast(temp.arena, &errStrList, baseStr8(stderrContent.data, stderrContent.len));
                }

                OSProcessWait(procHandle);
                OSProcessClose(procHandle);
                OSPipeCloseRead(stdoutPipe);
                OSPipeCloseRead(stderrPipe);

                value = bssAllocValueObj(scopeArena, bssAllocScope(scopeArena, null, false));

                BssSymTableSlotEntry *outEntry = null;
                bssScopePushEntry(value->obj, STR8_LIT("out"), &outEntry, false);
                outEntry->value = bssAllocValueStr8(scopeArena, Str8ListJoin(scopeArena, &outStrList, null));

                BssSymTableSlotEntry *errEntry = null;
                bssScopePushEntry(value->obj, STR8_LIT("err"), &errEntry, false);
                errEntry->value = bssAllocValueStr8(scopeArena, Str8ListJoin(scopeArena, &errStrList, null));
            }
            baseTempEnd(temp);
        }
        else
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'run' requires arguement of type string");
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'run' requires one arguement");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(ToString)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *arg = expr->call.args.first;
        BssValue *argValue = bssInterpreterInterpExpr(interp, scopeArena, arg);
        if (argValue != BSS_VALUE_ZERO)
        {
            value = bssAllocValueStr8(scopeArena, Str8FromBssValue(scopeArena, argValue));
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'tostring' requires one arguement");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Len)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *arg = expr->call.args.first;
        BssValue *argValue = bssInterpreterInterpExpr(interp, scopeArena, arg);
        if (argValue != BSS_VALUE_ZERO &&
            (argValue->kind == BSS_VALUE_STRING || argValue->kind == BSS_VALUE_ARRAY))
        {
            value = bssAllocValueInt(scopeArena, (argValue->kind == BSS_VALUE_ARRAY) ? argValue->array.len : argValue->str.len);
        }
        else
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'len' requires arguement of type string or array");
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'len' requires one arguement");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Join)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 2)
    {
        BssAstExpr *arrArg = expr->call.args.first;
        BssAstExpr *sepArg = expr->call.args.first->next;
        BssValue *arrVal = bssInterpreterInterpExpr(interp, scopeArena, arrArg);
        BssValue *sepVal = bssInterpreterInterpExpr(interp, scopeArena, sepArg);
        if (arrVal != BSS_VALUE_ZERO &&
            sepVal != BSS_VALUE_ZERO && 
            arrVal->kind == BSS_VALUE_ARRAY &&
            sepVal->kind == BSS_VALUE_STRING)
        {
            ArenaTemp temp = baseTempBegin(null, 0);

            Str8List values = {0};
            BASE_LIST_FOREACH(BssValue, val, arrVal->array)
            {
                Str8ListPushLast(temp.arena, &values, Str8FromBssValue(temp.arena, val));
            }
            
            value = bssAllocValueStr8(scopeArena, Str8ListJoin(scopeArena, &values, &(Str8ListJoinParams){.sep=sepVal->str}));

            baseTempEnd(temp);

        }
        else
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'join' requires arguement of type array followed by a argument string");
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'join' requires 2 arguements");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Qoute)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *arrArg = expr->call.args.first;
        BssValue *arrVal = bssInterpreterInterpExpr(interp, scopeArena, arrArg);
        if (arrVal != BSS_VALUE_ZERO)
        {
            ArenaTemp temp = baseTempBegin(&scopeArena, 1);

            if (arrVal->kind == BSS_VALUE_ARRAY)
            {
                BssValueList values = {0};

                BASE_LIST_FOREACH(BssValue, val, arrVal->array)
                {
                    str8 str = Str8PushPrintf( scopeArena, "\"%S\"", Str8FromBssValue(temp.arena, val));
                    BssValue *v = bssAllocValueStr8(scopeArena, str);
                    BssValueListPushNodeLast(&values, v);
                }
                
                value = bssAllocValueArray(scopeArena, values);
            }
            else
            {
                value = bssAllocValueStr8(scopeArena, Str8PushPrintf( scopeArena, "\"%S\"", Str8FromBssValue(temp.arena, arrVal)));
            }


            baseTempEnd(temp);

        }
        else
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'qoute' requires arguement of type array");
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'qoute' requires 1 arguement");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Getenv)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *arg = expr->call.args.first;
        BssValue *argValue = bssInterpreterInterpExpr(interp, scopeArena, arg);
        if (argValue != BSS_VALUE_ZERO && argValue->kind == BSS_VALUE_STRING)
        {
            value = bssAllocValueStr8(scopeArena, OSGetEnvironmentVar(scopeArena, argValue->str));
        }
        else
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'getenv' requires arguement of type string");
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'getenv' requires one arguement");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Hasflag)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *arg = expr->call.args.first;
        BssValue *argValue = bssInterpreterInterpExpr(interp, scopeArena, arg);
        if (argValue != BSS_VALUE_ZERO && 
            argValue->kind == BSS_VALUE_STRING)
        {
            bool found = false;
            BASE_LIST_FOREACH(Str8ListNode, node, interp->flags)
            {
                if (Str8Equals(node->val, argValue->str, 0))
                {
                    found = true;
                    break;
                }
            }
            value = bssAllocValueBool(scopeArena, found);
        }
        else
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'hasflag' requires arguement of type string");
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'hasflag' requires one arguement");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Pathexists)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *arg = expr->call.args.first;
        BssValue *argValue = bssInterpreterInterpExpr(interp, scopeArena, arg);
        if (argValue != BSS_VALUE_ZERO && 
            argValue->kind == BSS_VALUE_STRING)
        {
            value = bssAllocValueBool(scopeArena, OSPathExists(argValue->str));
        }
        else
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'hasflag' requires arguement of type string");
        }
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'hasflag' requires one arguement");
    }

    return value;
}

// copypath(path, dest, overwrite, recursive)
BSS_BUILTIN_FUNCTION_DEF(Copypath)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 4)
    {
        BssAstExpr *pathArg = expr->call.args.first;
        BssAstExpr *destArg = expr->call.args.first->next;
        BssAstExpr *overwriteArg = expr->call.args.first->next->next;
        BssAstExpr *recursiveArg = expr->call.args.first->next->next->next;

        BssValue *pathValue = bssInterpreterInterpExpr(interp, scopeArena, pathArg);
        BssValue *destValue = bssInterpreterInterpExpr(interp, scopeArena, destArg);
        BssValue *overwriteValue = bssInterpreterInterpExpr(interp, scopeArena, overwriteArg);
        BssValue *recursiveValue = bssInterpreterInterpExpr(interp, scopeArena, recursiveArg);

        if (pathValue == BSS_VALUE_ZERO ||
            pathValue->kind != BSS_VALUE_STRING)
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'copypath' requires first arg of type string");
            
            return value;
        }

        if (destValue == BSS_VALUE_ZERO ||
            destValue->kind != BSS_VALUE_STRING)
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'copypath' requires second arg of type string");
            return value;
        }

        if (overwriteValue == BSS_VALUE_ZERO ||
            overwriteValue->kind != BSS_VALUE_BOOL)
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'copypath' requires third arg of type bool");
            return value;
        }

        if (recursiveValue == BSS_VALUE_ZERO ||
            recursiveValue->kind != BSS_VALUE_BOOL)
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'copypath' requires fourth arg of type bool");
            return value;
        }
        
        OSPathSetAttribute(destValue->str, OS_FILEATTR_NORMAL, true);
        value = bssAllocValueBool(scopeArena, OSPathCopy(pathValue->str, destValue->str, overwriteValue->num, recursiveValue->num));
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'copypath' requires 4 arguements");
    }

    return value;
}

BSS_BUILTIN_FUNCTION_DEF(Deletepath)
{
    BssValue *value = BSS_VALUE_VOID_VALUE;
    
    if (expr->call.args.len == 1)
    {
        BssAstExpr *pathArg = expr->call.args.first;

        BssValue *pathValue = bssInterpreterInterpExpr(interp, scopeArena, pathArg);

        if (pathValue == BSS_VALUE_ZERO ||
            pathValue->kind != BSS_VALUE_STRING)
        {
            bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'deletepath' requires first arg of type string");
            
            return value;
        }

        value = bssAllocValueBool(scopeArena, OSPathDelete(pathValue->str, true));
    }
    else
    {
        bssInterpreterError(interp, expr->startTok.pos, expr->endTok.pos, "Builtin function 'deletepath' requires 1 arguements");
    }

    return value;
}