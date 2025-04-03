using System;
using System.Collections.Generic;
using System.IO;
using System.Text.RegularExpressions;
using UnityEngine;

public class LuaParser
{
    public static Dictionary<string, object> ReadLuaFileToMap(string filePath)
    {
        if (!File.Exists(filePath))
        {
            Debug.LogError("El archivo Lua no existe en la ruta especificada: " + filePath);
            return null;
        }

        try
        {
            string luaCode = File.ReadAllText(filePath);
            // Remove comments
            luaCode = Regex.Replace(luaCode, @"--.*$", "", RegexOptions.Multiline);
            return ParseLuaTable(luaCode);
        }
        catch (Exception ex)
        {
            Debug.LogError("Error al leer el archivo Lua: " + ex.Message);
            return null;
        }
    }

    private static Dictionary<string, object> ParseLuaTable(string luaCode)
    {
        Dictionary<string, object> map = new Dictionary<string, object>();
        int startIndex = luaCode.IndexOf('{');
        int endIndex = FindMatchingClosingBrace(luaCode, startIndex);

        if (startIndex == -1 || endIndex == -1)
        {
            Debug.LogError("Formato de tabla Lua no válido.");
            return null;
        }

        string tableContent = luaCode.Substring(startIndex + 1, endIndex - startIndex - 1).Trim();
        int pos = 0;

        while (pos < tableContent.Length)
        {
            SkipWhitespace(tableContent, ref pos);
            if (pos >= tableContent.Length) break;

            // Parse key
            string key = null;
            if (tableContent[pos] == '[')
            {
                // Handle [key] = value syntax
                pos++;
                int keyStart = pos;
                while (pos < tableContent.Length && tableContent[pos] != ']') pos++;
                if (pos >= tableContent.Length) break;
                key = tableContent.Substring(keyStart, pos - keyStart).Trim('"', '\'', ' ');
                pos++; // Skip ]
                SkipWhitespace(tableContent, ref pos);
                if (pos >= tableContent.Length || tableContent[pos] != '=') break;
                pos++; // Skip =
            }
            else if (char.IsLetterOrDigit(tableContent[pos]) || tableContent[pos] == '_' || tableContent[pos] == '"' || tableContent[pos] == '\'')
            {
                // Handle key = value syntax
                int keyStart = pos;
                while (pos < tableContent.Length && 
                      (char.IsLetterOrDigit(tableContent[pos]) || tableContent[pos] == '_' || 
                       tableContent[pos] == '"' || tableContent[pos] == '\'')) pos++;
                key = tableContent.Substring(keyStart, pos - keyStart).Trim('"', '\'', ' ');
                SkipWhitespace(tableContent, ref pos);
                if (pos >= tableContent.Length || tableContent[pos] != '=') break;
                pos++; // Skip =
            }
            else if (tableContent[pos] == '{')
            {
                // Handle array element (no key)
                object value2 = ParseValue(tableContent, ref pos);
                if (value2 != null)
                {
                    // For array elements, use index as key
                    key = map.Count.ToString();
                    map[key] = value2;
                }
                continue;
            }
            else
            {
                pos++;
                continue;
            }

            SkipWhitespace(tableContent, ref pos);
            if (pos >= tableContent.Length) break;

            // Parse value
            object value = ParseValue(tableContent, ref pos);
            if (key != null && value != null)
            {
                map[key] = value;
            }

            SkipWhitespace(tableContent, ref pos);
            if (pos < tableContent.Length && tableContent[pos] == ',') pos++;
        }

        return map;
    }

    private static object ParseValue(string text, ref int pos)
    {
        SkipWhitespace(text, ref pos);
        if (pos >= text.Length) return null;

        if (text[pos] == '{')
        {
            int start = pos;
            int end = FindMatchingClosingBrace(text, start);
            if (end == -1) return null;
            
            string tableContent = text.Substring(start, end - start + 1);
            pos = end + 1;
            
            // Check if it's an array (all elements are values without keys)
            bool isArray = true;
            int tempPos = 1;
            while (tempPos < tableContent.Length - 1)
            {
                SkipWhitespace(tableContent, ref tempPos);
                if (tempPos >= tableContent.Length - 1) break;
                
                if (tableContent[tempPos] == '[' || 
                    (char.IsLetterOrDigit(tableContent[tempPos]) && 
                     tableContent.IndexOf('=', tempPos) < tableContent.IndexOf('{', tempPos) && 
                     tableContent.IndexOf('=', tempPos) < tableContent.IndexOf(',', tempPos)))
                {
                    isArray = false;
                    break;
                }
                
                // Skip to next element
                while (tempPos < tableContent.Length - 1 && tableContent[tempPos] != ',' && tableContent[tempPos] != '{') tempPos++;
                if (tableContent[tempPos] == '{')
                {
                    tempPos = FindMatchingClosingBrace(tableContent, tempPos) + 1;
                }
                if (tableContent[tempPos] == ',') tempPos++;
            }

            if (isArray)
            {
                return ParseLuaList(tableContent);
            }
            else
            {
                return ParseLuaTable(tableContent);
            }
        }
        else if (text[pos] == '"' || text[pos] == '\'')
        {
            return ParseString(text, ref pos);
        }
        else if (char.IsDigit(text[pos]) || text[pos] == '-' || text[pos] == '.')
        {
            return ParseNumber(text, ref pos);
        }
        else if (pos + 4 <= text.Length && text.Substring(pos, 4) == "true")
        {
            pos += 4;
            return true;
        }
        else if (pos + 5 <= text.Length && text.Substring(pos, 5) == "false")
        {
            pos += 5;
            return false;
        }
        else
        {
            return ParseIdentifier(text, ref pos);
        }
    }

    private static string ParseString(string text, ref int pos)
    {
        char quote = text[pos];
        pos++;
        int start = pos;
        while (pos < text.Length && text[pos] != quote)
        {
            if (text[pos] == '\\') pos++; // Skip escaped characters
            pos++;
        }
        string result = text.Substring(start, pos - start);
        if (pos < text.Length && text[pos] == quote) pos++;
        return result;
    }

    private static object ParseNumber(string text, ref int pos)
    {
        int start = pos;
        if (text[pos] == '-') pos++;
        while (pos < text.Length && (char.IsDigit(text[pos]) || text[pos] == '.')) pos++;
        
        string numStr = text.Substring(start, pos - start);
        if (numStr.Contains("."))
        {
            if (float.TryParse(numStr, out float floatVal)) return floatVal;
        }
        else
        {
            if (int.TryParse(numStr, out int intVal)) return intVal;
        }
        return numStr; // Fallback
    }

    private static string ParseIdentifier(string text, ref int pos)
    {
        int start = pos;
        while (pos < text.Length && (char.IsLetterOrDigit(text[pos]) || text[pos] == '_' || text[pos] == '.' || text[pos] == ':')){
            pos++;
        }
        return text.Substring(start, pos - start);
    }

    private static List<object> ParseLuaList(string listContent)
    {
        List<object> list = new List<object>();
        int pos = 1; // Skip opening {
        
        while (pos < listContent.Length - 1)
        {
            SkipWhitespace(listContent, ref pos);
            if (pos >= listContent.Length - 1) break;
            
            object value = ParseValue(listContent, ref pos);
            if (value != null)
            {
                list.Add(value);
            }
            
            SkipWhitespace(listContent, ref pos);
            if (pos < listContent.Length - 1 && listContent[pos] == ',') pos++;
        }
        
        return list;
    }

    private static int FindMatchingClosingBrace(string text, int startPos)
    {
        int level = 0;
        for (int i = startPos; i < text.Length; i++)
        {
            if (text[i] == '{') level++;
            else if (text[i] == '}') level--;
            
            if (level == 0) return i;
        }
        return -1;
    }

    private static void SkipWhitespace(string text, ref int pos)
    {
        while (pos < text.Length && char.IsWhiteSpace(text[pos]))
        {
            pos++;
        }
    }

    public static void PrintDictionary(Dictionary<string, object> dictionary, string indent = "")
    {
        if (dictionary == null)
        {
            Debug.Log(indent + "null");
            return;
        }

        foreach (var kvp in dictionary)
        {
            if (kvp.Value is Dictionary<string, object> nestedDictionary)
            {
                Debug.Log(indent + kvp.Key + ": {");
                PrintDictionary(nestedDictionary, indent + "  ");
                Debug.Log(indent + "}");
            }
            else if (kvp.Value is List<object> list)
            {
                Debug.Log(indent + kvp.Key + ": [");
                PrintList(list, indent + "  ");
                Debug.Log(indent + "]");
            }
            else
            {
                Debug.Log(indent + kvp.Key + ": " + kvp.Value);
            }
        }
    }

    public static void PrintList(List<object> list, string indent)
    {
        if (list == null)
        {
            Debug.Log(indent + "null");
            return;
        }

        foreach (var item in list)
        {
            if (item is Dictionary<string, object> nestedDictionary)
            {
                Debug.Log(indent + "{");
                PrintDictionary(nestedDictionary, indent + "  ");
                Debug.Log(indent + "}");
            }
            else if (item is List<object> nestedList)
            {
                Debug.Log(indent + "[");
                PrintList(nestedList, indent + "  ");
                Debug.Log(indent + "]");
            }
            else
            {
                Debug.Log(indent + item);
            }
        }
    }
}