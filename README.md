  # Huffman Compression Web Service

A complete web-based file compression/decompression system using Huffman coding algorithm. The project demonstrates Data Structures and Algorithms (DSA) concepts with a C++ backend and modern web interface.

## 🎯 Project Overview

This project implements:
- **Huffman Coding Algorithm** (C++ implementation)
- **Web Server** using Crow C++ framework
- **Interactive Web Interface** for file upload and compression
- **Real-time compression statistics**
- **Bidirectional encoding and decoding**

## 🏗️ Architecture

### Backend (C++)
- **Huffman.h/cpp**: Core compression/decompression algorithms
  - Binary tree construction using min-heap (priority queue)
  - Huffman code generation via tree traversal
  - Encoding and decoding functions
  
- **server.cpp**: Web server using Crow framework
  - REST API endpoints for compression and decompression
  - Multipart file upload handling
  - JSON request/response processing

### Frontend (HTML/JavaScript)
- **index.html**: Single-page web application
  - File upload interface
  - Real-time compression results display
  - Automatic decompression form filling
  - Download functionality for decoded files

## 📚 Data Structures Used

1. **Binary Tree (Huffman Tree)**
   - Leaf nodes: characters with frequencies
   - Internal nodes: combined frequencies
   - Used for optimal code generation

2. **Min-Heap (Priority Queue)**
   - Stores nodes sorted by frequency
   - Enables greedy algorithm for tree construction
   - Implemented using `std::priority_queue`

3. **Hash Map (Unordered Map)**
   - Character-to-frequency mapping
   - Character-to-code mapping
   - O(1) lookup for encoding/decoding

## 🔧 How It Works

### Compression Process:
1. **Count Frequencies**: Scan input text and count each character's occurrence
2. **Build Huffman Tree**: Use min-heap to construct optimal binary tree
3. **Generate Codes**: Traverse tree (left=0, right=1) to create variable-length codes
4. **Encode Text**: Replace each character with its Huffman code
5. **Return Results**: Send encoded data + code map to client

### Decompression Process:
1. **Receive Encoded Data**: Get binary string and code map from client
2. **Create Reverse Map**: Build code-to-character lookup table
3. **Decode Bits**: Match bit sequences to characters using reverse map
4. **Return Original Text**: Send decoded text to client

## 🚀 Setup and Running

### Prerequisites:
- C++ compiler (GCC/Clang with C++17 support)
- Crow C++ framework (header-only, included in project)
- CMake (optional, for building)

### Compilation:
```bash
# Navigate to project directory
cd "/Web-based-Huffman-Compression"

# Compile the server
g++ src/server.cpp src/Huffman.cpp src/Huffman.h -o server -std=c++17 -I./Crow/include -I/usr/include/x86_64-linux-gnu -DCROW_USE_BOOST -lpthread -lboost_system -lssl -lcrypto

# Run the server
./server
```

### Usage:
1. Start the server (it will listen on port 8080)
2. Open browser and navigate to: `http://localhost:8080`
3. Upload a .txt file in the "Compress File" section
4. View compression statistics and encoded data
5. Click "Decompress" to restore the original text
6. Download decoded text if needed

## 📊 Compression Statistics

The application calculates:
- **Compression Ratio**: `1 - (compressed_bits / original_bits)`
- **Original Size**: `characters × 8 bits` (ASCII encoding)
- **Compressed Size**: Number of bits in encoded string
- **Compression Percentage**: Ratio displayed as percentage

Example:
- Original: 100 characters = 800 bits
- Compressed: 450 bits
- Compression ratio: 1 - (450/800) = 0.4375 = 43.75%

## 📝 Files Structure

```
DSA project/
├── src/
│   ├── Huffman.h         # Huffman class and structures declaration
│   ├── Huffman.cpp       # Huffman algorithm implementation
│   └── server.cpp        # Crow web server implementation
├── templates/
│   └── index.html        # Web interface
├── Crow/                 # Crow framework (header-only)
├── sample_test.txt       # Sample file for testing
├── README.md             # This file
└── server                # Compiled executable
```
