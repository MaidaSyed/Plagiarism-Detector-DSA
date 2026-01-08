import sys
import os
import re
from docx import Document
import pdfplumber

def clean_text(raw):
    """
    Remove extra spaces and normalize text.
    """
    cleaned = raw.replace("\n", " ")
    cleaned = re.sub(r'\s+', ' ', cleaned)
    return cleaned.strip()

def split_text(text, ext):
    """
    Split text into sentences or statements.
    """
    if ext in ['cpp', 'c', 'h', 'py']:
        # Split by semicolon for code files
        sentences = text.split(';')
    else:
        # Split by full stop for normal text
        sentences = re.split(r'(?<=[.!?])\s+', text)

    # Strip whitespace and remove empty lines
    return [s.strip() for s in sentences if s.strip()]

def extract_text(file_path):
    ext = os.path.splitext(file_path)[1].lower()[1:]  # remove dot
    text = ""

    try:
        if ext == 'pdf':
            raw = ""
            with pdfplumber.open(file_path) as pdf:
                for page in pdf.pages:
                    extract = page.extract_text()
                    if extract:
                        raw += extract + " "
            text = clean_text(raw)

        elif ext == 'docx':
            raw = ""
            doc = Document(file_path)
            for para in doc.paragraphs:
                raw += para.text + " "
            text = clean_text(raw)

        else:  # txt, cpp, c, h, py, etc
            with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
                raw = f.read()
            text = clean_text(raw)

        lines = split_text(text, ext)

        for line in lines:
            print(line)

    except Exception as e:
        print(f"Error: {str(e)}")

if __name__ == "__main__":
    if len(sys.argv) > 1:
        extract_text(sys.argv[1])
    else:
        print("Error: No file path provided")
