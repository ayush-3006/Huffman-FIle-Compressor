const express = require("express");
const multer = require("multer");
const { exec } = require("child_process");
const path = require("path");
const fs = require("fs");

const app = express();
const upload = multer({ dest: "uploads/" });

app.use(express.static("public"));

const HUFFMAN_BIN = path.join(__dirname, "huffman.exe");

function parseOutput(stdout) {
  const result = {};
  stdout.split("\n").forEach((line) => {
    const [key, val] = line.split(":");
    if (key && val !== undefined) result[key.trim()] = val.trim();
  });
  return result;
}

app.post("/compress", upload.single("file"), (req, res) => {
  if (!req.file) return res.status(400).json({ error: "No file uploaded" });

  const input = req.file.path;
  const output = input + ".huff";

  exec(`"${HUFFMAN_BIN}" compress "${input}" "${output}"`, (err, stdout, stderr) => {
    if (err) return res.status(500).json({ error: stderr || err.message });

    const stats = parseOutput(stdout);
    const fileData = fs.readFileSync(output);

    res.json({
      filename: req.file.originalname + ".huff",
      data: fileData.toString("base64"),
      originalSize: parseInt(stats.ORIGINAL),
      compressedSize: parseInt(stats.COMPRESSED),
      ratio: parseFloat(stats.RATIO).toFixed(2),
      time: stats.TIME,
    });

    fs.unlinkSync(input);
    fs.unlinkSync(output);
  });
});

app.post("/decompress", upload.single("file"), (req, res) => {
  if (!req.file) return res.status(400).json({ error: "No file uploaded" });

  const input = req.file.path;
  const output = input + ".out";

  exec(`"${HUFFMAN_BIN}" decompress "${input}" "${output}"`, (err, stdout, stderr) => {
    if (err) return res.status(500).json({ error: stderr || err.message });

    const stats = parseOutput(stdout);
    const fileData = fs.readFileSync(output);

    res.json({
      filename: req.file.originalname.replace(".huff", "") || "decompressed.txt",
      data: fileData.toString("base64"),
      time: stats.TIME,
    });

    fs.unlinkSync(input);
    fs.unlinkSync(output);
  });
});

const PORT = 3000;
app.listen(PORT, () => console.log(`Server running at http://localhost:${PORT}`));
