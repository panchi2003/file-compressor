#include <iostream>
using namespace std;
#include <unordered_map>
#include <string>
#include <queue>

struct Node
{
    char data;
    int freq;
    Node *left;
    Node *right;

    Node(char d, int f)
    {
        data = d;
        freq = f;
        left = right = NULL;
    }
};
struct compare
{
    bool operator()(Node *a, Node *b)
    {
        return a->freq > b->freq; // min heap
    }
};
string readFile(string filename);
unordered_map<char, int> BuildCharacterFrequencyTable(const string &input);
priority_queue<Node *, vector<Node *>, compare> buildMinHeap(unordered_map<char, int> &);
Node *buildHuffmanTree(priority_queue<Node *, vector<Node *>, compare> &);
void generateCodes(Node *, string, unordered_map<char, string> &);
string encode(const string &, unordered_map<char, string> &);
string decode(string, Node *);
void writeFile(string, string);
unordered_map<char, string> huffmanCode;
Node *root = NULL;
string encodedData = "";
string originalData = "";

void compressFile(string filename)
{
    originalData = readFile(filename);

    if (originalData == "")
    {
        cout << "Error: File is empty or not found\n";
        return;
    }

    auto freqTable = BuildCharacterFrequencyTable(originalData);
    auto pq = buildMinHeap(freqTable);
    root = buildHuffmanTree(pq);
    if (root == NULL)
    {
        cout << "Error: Empty file\n";
        return;
    }

    huffmanCode.clear();
    generateCodes(root, "", huffmanCode);

    encodedData = encode(originalData, huffmanCode);

    writeFile("compressed.txt", encodedData);

    cout << "\nCompression Done!\n";
    cout << "Original size: " << originalData.size() * 8 << " bits\n";
    cout << "Compressed size: " << encodedData.size() << " bits\n";
}
void showCodes()
{
    if (huffmanCode.empty())
    {
        cout << "No codes available. Compress first!\n";
        return;
    }

    cout << "\nHuffman Codes:\n";
    for (auto pair : huffmanCode)
    {
        if (pair.first == ' ')
            cout << "'space' : " << pair.second << endl;
        else
            cout << "'" << pair.first << "' : " << pair.second << endl;
    }
}
void decompressFile()
{
    if (encodedData == "" || root == NULL)
    {
        cout << "Nothing to decompress!\n";
        return;
    }

    string decoded = decode(encodedData, root);

    writeFile("decompressed.txt", decoded);

    cout << "\nDecompression Done!\n";

    if (decoded == originalData)
        cout << "SUCCESS: File recovered correctly\n";
    else
        cout << "ERROR: Data mismatch\n";
}

priority_queue<Node *, vector<Node *>, compare> buildMinHeap(unordered_map<char, int> &freqTable)
{
    priority_queue<Node *, vector<Node *>, compare> pq;

    for (auto &pair : freqTable)
    {
        pq.push(new Node(pair.first, pair.second));
    }

    return pq;
}
Node *buildHuffmanTree(priority_queue<Node *, vector<Node *>, compare> &pq)
{
    if (pq.empty())
        return NULL;

    while (pq.size() > 1)
    {
        Node *left = pq.top();
        pq.pop();
        Node *right = pq.top();
        pq.pop();

        Node *newNode = new Node('\0', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        pq.push(newNode);
    }

    return pq.top();
}
void generateCodes(Node *root, string code, unordered_map<char, string> &huffmanCode)
{
    if (!root)
        return;

    // Leaf node
    if (!root->left && !root->right)
    {
        if (code == "")
            code = "0"; // edge case
        huffmanCode[root->data] = code;
    }

    generateCodes(root->left, code + "0", huffmanCode);
    generateCodes(root->right, code + "1", huffmanCode);
}
unordered_map<char, int> BuildCharacterFrequencyTable(const string &input)
{
    unordered_map<char, int> freqTable;
    for (char ch : input)
    {
        freqTable[ch]++;
    }
    return freqTable;
}

#include <fstream>

string readFile(string filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Error: File not found!" << endl;
        return "";
    }

    string content, line;

    while (getline(file, line))
    {
        content += line + '\n';
    }

    return content;
}
string encode(const string &input, unordered_map<char, string> &huffmanCode)
{
    string encoded = "";

    for (char ch : input)
    {
        encoded += huffmanCode[ch];
    }

    return encoded;
}

void writeFile(string filename, string data)
{
    ofstream file(filename);

    if (!file)
    {
        cout << "Error writing file!" << endl;
        return;
    }

    file << data;
    file.close();
}
 

string decode(string encodedData, Node *root)
{
    string decoded = "";
    Node *current = root;

    for (char bit : encodedData)
    {
        if (bit == '0')
            current = current->left;
        else
            current = current->right;

        if (!current->left && !current->right)
        {
            decoded += current->data;
            current = root;
        }
    }

    return decoded;
}
int main()
{
    string input = readFile("input.txt");

    if (input == "")
    {
        cout << "Empty file\n";
        return 0;
    }

    auto freqTable = BuildCharacterFrequencyTable(input);
    auto pq = buildMinHeap(freqTable);
    Node *root = buildHuffmanTree(pq);

    unordered_map<char, string> huffmanCode;
    generateCodes(root, "", huffmanCode);

    string encodedData = encode(input, huffmanCode);
    writeFile("compressed.txt", encodedData);

 
    string decodedData = decode(encodedData, root);
    writeFile("decompressed.txt", decodedData);

    return 0;
}

/*Note: Compression ratio may increase because data is stored as text bits instead of binary format.*/