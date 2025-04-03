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
            Debug.Log("Contenido del archivo Lua: " + luaCode);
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
        int endIndex = luaCode.LastIndexOf('}');

        if (startIndex == -1 || endIndex == -1)
        {
            Debug.LogError("Formato de tabla Lua no válido.");
            return null;
        }

        string tableContent = luaCode.Substring(startIndex + 1, endIndex - startIndex - 1);
        tableContent = Regex.Replace(tableContent, @"\s*--.*$", "", RegexOptions.Multiline); // Quitar comentarios

        int currentPos = 0;
        while (currentPos < tableContent.Length)
        {
            string key = ParseKey(tableContent, ref currentPos);
            if (key == null) break;

            object value = ParseValue(tableContent, ref currentPos);
            map[key] = value;
        }

        return map;
    }

    private static string ParseKey(string text, ref int pos)
    {
        SkipWhitespace(text, ref pos);
        if (pos >= text.Length) return null;

        string key = "";
        if (text[pos] == '[')
        {
            pos++;
            while (pos < text.Length && text[pos] != ']')
            {
                key += text[pos++];
            }
            if (pos < text.Length) pos++; // Skip ']'
            SkipWhitespace(text, ref pos);
            if (pos >= text.Length || text[pos] != '=') return null;
            pos++; // Skip '='
        }
        else
        {
            while (pos < text.Length && (char.IsLetterOrDigit(text[pos]) || text[pos] == '_'))
            {
                key += text[pos++];
            }
            SkipWhitespace(text, ref pos);
            if (pos >= text.Length || text[pos] != '=') return null;
            pos++; // Skip '='
        }
        SkipWhitespace(text, ref pos);
        return key.Trim();
    }

    private static object ParseValue(string text, ref int pos)
    {
        SkipWhitespace(text, ref pos);
        if (pos >= text.Length) return null;

        if (text[pos] == '{')
        {
            return ParseLuaTableOrList(text, ref pos);
        }
        else if (text[pos] == '"')
        {
            return ParseString(text, ref pos);
        }
        else if (char.IsDigit(text[pos]) || text[pos] == '-' || text[pos] == '.')
        {
            return ParseNumberOrBool(text, ref pos);
        }
        else if (text.Substring(pos, 4) == "true" || text.Substring(pos, 5) == "false")
        {
            return ParseNumberOrBool(text, ref pos);
        }
        else
        {
            return ParseOther(text, ref pos);
        }
    }

    private static object ParseLuaTableOrList(string text, ref int pos)
    {
        SkipWhitespace(text, ref pos);
        if (pos >= text.Length) return null;

        if (text[pos] == '{')
        {
            int start = pos;
            int end = FindEndOfTableOrList(text, ref pos);
            string tableContent = text.Substring(start, end - start + 1);

            if (IsList(tableContent))
            {
                return ParseLuaList(tableContent);
            }
            else
            {
                return ParseLuaTable(tableContent);
            }
        }
        return null;
    }

    private static int FindEndOfTableOrList(string text, ref int pos)
    {
        int bracketCount = 0;
        int startIndex = pos;
        while (pos < text.Length)
        {
            if (text[pos] == '{') bracketCount++;
            else if (text[pos] == '}') bracketCount--;

            if (bracketCount == 0 && pos > startIndex)
            {
                return pos;
            }
            pos++;
        }
        return -1;
    }

    private static bool IsList(string tableContent)
    {
        return !tableContent.Contains("=");
    }

    private static List<object> ParseLuaList(string listContent)
    {
        List<object> list = new List<object>();
        int currentPos = 1; // Skip the initial '{'
        while (currentPos < listContent.Length - 1) // -1 to skip the final '}'
        {
            object value = ParseValue(listContent, ref currentPos);
            if (value != null)
            {
                list.Add(value);
            }
            SkipWhitespace(listContent, ref currentPos);
            if (currentPos < listContent.Length - 1 && listContent[currentPos] == ',')
            {
                currentPos++;
            }
        }
        return list;
    }
    
    private static string ParseString(string text, ref int pos)
    {
        pos++; // Skip '"'
        string str = "";
        while (pos < text.Length && text[pos] != '"')
        {
            str += text[pos++];
        }
        if (pos < text.Length) pos++; // Skip '"'
        SkipWhitespace(text, ref pos);
        if (pos < text.Length && text[pos] == ',') pos++; // Skip ','
        return str;
    }

    private static object ParseNumberOrBool(string text, ref int pos)
    {
        string numStr = "";
        while (pos < text.Length && (char.IsDigit(text[pos]) || text[pos] == '-' || text[pos] == '.' || text[pos] == 't' || text[pos] == 'f' || text[pos] == 'r' || text[pos] == 'u' || text[pos] == 'l' || text[pos] == 's' || text[pos] == 'e'))
        {
            numStr += text[pos++];
        }
        SkipWhitespace(text, ref pos);
        if (pos < text.Length && text[pos] == ',') pos++; // Skip ','

        if (int.TryParse(numStr, out int intVal)) return intVal;
        if (float.TryParse(numStr, out float floatVal)) return floatVal;
        if (bool.TryParse(numStr, out bool boolVal)) return boolVal;
        return numStr; // Fallback
    }

    private static string ParseOther(string text, ref int pos){
        string other = "";
        while(pos < text.Length && (char.IsLetterOrDigit(text[pos]) || text[pos] == '_')){
            other+=text[pos++];
        }
        SkipWhitespace(text, ref pos);
        if(pos < text.Length && text[pos] == ',') pos++;
        return other;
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