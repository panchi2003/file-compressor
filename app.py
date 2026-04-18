import os
from flask import Flask, render_template, request

app = Flask(__name__)

@app.route('/')
def home():
    return render_template('index.html')


@app.route('/compress', methods=['POST'])
def compress():
    file = request.files.get('file')

    if not file or file.filename == '':
        return render_template('index.html', result="No file selected")

    file.save("input.txt")

    print("Before EXE")
    os.system(".\\huffman.exe")
    print("After EXE")

    if not os.path.exists("compressed.txt"):
        return render_template('index.html', result="Compression failed!")

    original_size = os.path.getsize("input.txt")
    compressed_size = os.path.getsize("compressed.txt")

    if original_size == 0:
        ratio = 0
    else:
        ratio = (compressed_size / original_size) * 100

    return render_template('index.html',
        result=f"""
Original Size: {original_size} bytes  
Compressed Size: {compressed_size} bytes  
Compression Ratio: {ratio:.2f}%  
""")


@app.route('/decompress', methods=['POST'])
def decompress():

    os.system(".\\huffman.exe")

    if not os.path.exists("decompressed.txt"):
        return render_template('index.html', result="Decompression failed!")

    decompressed_size = os.path.getsize("decompressed.txt")

    return render_template('index.html',
        result=f"Decompressed Size: {decompressed_size} bytes")


if __name__ == '__main__':
    app.run(debug=True)