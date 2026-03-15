import tkinter as tk
from tkinter import filedialog, messagebox, ttk
import subprocess
import os
import re
import sys

STEG_CMD = "./steg_app"
if os.name == 'nt' and os.path.exists("./steg_app.exe"):
    STEG_CMD = "./steg_app.exe"

class StegGUI(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Image Steganography")
        self.geometry("600x500")
        self.resizable(False, False)

        # Main notebook (Tab controller)
        self.notebook = ttk.Notebook(self)
        self.notebook.pack(pady=10, expand=True, fill='both')

        # Tabs
        self.tab_encode_text = ttk.Frame(self.notebook)
        self.tab_decode_text = ttk.Frame(self.notebook)
        self.tab_encode_image = ttk.Frame(self.notebook)
        self.tab_decode_image = ttk.Frame(self.notebook)

        self.notebook.add(self.tab_encode_text, text="Encode Text")
        self.notebook.add(self.tab_decode_text, text="Decode Text")
        self.notebook.add(self.tab_encode_image, text="Encode Image")
        self.notebook.add(self.tab_decode_image, text="Decode Image")

        # Setup Tabs
        self.setup_encode_text()
        self.setup_decode_text()
        self.setup_encode_image()
        self.setup_decode_image()

        # Output Console
        self.console_frame = tk.Frame(self)
        self.console_frame.pack(fill='both', padx=10, pady=10, expand=True)
        tk.Label(self.console_frame, text="Console Output:", font=("Arial", 9, "bold")).pack(anchor='w')
        self.console = tk.Text(self.console_frame, height=8, state='disabled', bg="#f4f4f4", fg="#333", font=("Consolas", 9))
        self.console.pack(fill='both', expand=True)

    def log(self, message, is_error=False):
        self.console.config(state='normal')
        self.console.insert(tk.END, message + "\n")
        if is_error:
             self.console.tag_add("error", "end-2l", "end-1l")
             self.console.tag_config("error", foreground="red")
        self.console.see(tk.END)
        self.console.config(state='disabled')

    def clear_log(self):
        self.console.config(state='normal')
        self.console.delete(1.0, tk.END)
        self.console.config(state='disabled')

    def run_command(self, args):
        self.clear_log()
        cmd = [STEG_CMD] + args
        self.log(f"> Executing: {' '.join(cmd)}")
        if not os.path.exists(STEG_CMD) and not os.path.exists("steg_app.exe"):
            self.log("Error: 'steg_app' binary not found. Please compile it first.", True)
            return

        try:
            result = subprocess.run(cmd, capture_output=True, text=True, check=True)
            if result.stdout: 
                self.log(result.stdout)
                
                # Auto-open output files
                # Looks for patterns like "saved as 'xxx'" or "Converted to 'xxx'"
                match = re.search(r"(?i)(?:saved as|converted to)\s+'([^']+)'", result.stdout)
                if match:
                    filepath = match.group(1)
                    if os.path.exists(filepath):
                        self.log(f"> Automatically opening: {filepath}")
                        try:
                            if sys.platform == "win32":
                                os.startfile(filepath)
                            elif sys.platform == "darwin":
                                subprocess.run(["open", filepath])
                            else:
                                subprocess.run(["xdg-open", filepath])
                        except Exception as open_e:
                            self.log(f"[Warning] Could not open file: {open_e}", True)
                            
            if result.stderr: self.log(result.stderr, True)
            self.log("[Success] Operation Completed.", False)
        except subprocess.CalledProcessError as e:
            if e.stdout: self.log(e.stdout)
            if e.stderr: self.log(e.stderr, True)
            self.log(f"[Error] Command failed with exit code {e.returncode}", True)
        except Exception as e:
             self.log(f"[Error] Unexpected error: {str(e)}", True)

    def browse_file(self, entry, filetypes=(("All Files", "*.*"),)):
        filename = filedialog.askopenfilename(filetypes=filetypes)
        if filename:
            entry.delete(0, tk.END)
            entry.insert(0, filename)
            
    def setup_encode_text(self):
        frame = self.tab_encode_text
        
        tk.Label(frame, text="Carrier Image:").grid(row=0, column=0, padx=10, pady=10, sticky='w')
        self.et_input = tk.Entry(frame, width=50)
        self.et_input.grid(row=0, column=1)
        tk.Button(frame, text="Browse", command=lambda: self.browse_file(self.et_input, (("Images", "*.png *.bmp"),))).grid(row=0, column=2, padx=5)

        tk.Label(frame, text="Secret Message:").grid(row=1, column=0, padx=10, pady=10, sticky='w')
        self.et_msg = tk.Entry(frame, width=50)
        self.et_msg.grid(row=1, column=1)

        tk.Label(frame, text="Output Image:").grid(row=2, column=0, padx=10, pady=10, sticky='w')
        self.et_output = tk.Entry(frame, width=50)
        self.et_output.insert(0, "encoded_secret.png")
        self.et_output.grid(row=2, column=1)

        tk.Button(frame, text="Encode Text", width=20, bg="#4CAF50", fg="white", font=("Arial", 10, "bold"),
                  command=lambda: self.run_command(["encode-text", self.et_input.get(), self.et_msg.get(), self.et_output.get()])).grid(row=3, column=1, pady=20)

    def setup_decode_text(self):
        frame = self.tab_decode_text
        
        tk.Label(frame, text="Encoded Image:").grid(row=0, column=0, padx=10, pady=20, sticky='w')
        self.dt_input = tk.Entry(frame, width=50)
        self.dt_input.grid(row=0, column=1)
        tk.Button(frame, text="Browse", command=lambda: self.browse_file(self.dt_input, (("Images", "*.png *.bmp"),))).grid(row=0, column=2, padx=5)

        tk.Button(frame, text="Decode Text", width=20, bg="#2196F3", fg="white", font=("Arial", 10, "bold"),
                  command=lambda: self.run_command(["decode-text", self.dt_input.get()])).grid(row=1, column=1, pady=20)

    def setup_encode_image(self):
        frame = self.tab_encode_image
        
        tk.Label(frame, text="Carrier Image:").grid(row=0, column=0, padx=10, pady=10, sticky='w')
        self.ei_carrier = tk.Entry(frame, width=50)
        self.ei_carrier.grid(row=0, column=1)
        tk.Button(frame, text="Browse", command=lambda: self.browse_file(self.ei_carrier, (("Images", "*.png *.bmp"),))).grid(row=0, column=2, padx=5)

        tk.Label(frame, text="Secret Image:").grid(row=1, column=0, padx=10, pady=10, sticky='w')
        self.ei_secret = tk.Entry(frame, width=50)
        self.ei_secret.grid(row=1, column=1)
        tk.Button(frame, text="Browse", command=lambda: self.browse_file(self.ei_secret, (("Images", "*.png *.pbm *.jpg *.jpeg *.bmp"), ("All Files", "*.*")))).grid(row=1, column=2, padx=5)

        tk.Label(frame, text="Output Image:").grid(row=2, column=0, padx=10, pady=10, sticky='w')
        self.ei_output = tk.Entry(frame, width=50)
        self.ei_output.insert(0, "encoded_image.png")
        self.ei_output.grid(row=2, column=1)

        tk.Button(frame, text="Encode Image", width=20, bg="#FF9800", fg="white", font=("Arial", 10, "bold"),
                  command=lambda: self.run_command(["encode-image", self.ei_carrier.get(), self.ei_secret.get(), self.ei_output.get()])).grid(row=3, column=1, pady=20)

    def setup_decode_image(self):
        frame = self.tab_decode_image
        
        tk.Label(frame, text="Encoded Image:").grid(row=0, column=0, padx=10, pady=10, sticky='w')
        self.di_input = tk.Entry(frame, width=50)
        self.di_input.grid(row=0, column=1)
        tk.Button(frame, text="Browse", command=lambda: self.browse_file(self.di_input, (("Images", "*.png *.bmp"),))).grid(row=0, column=2, padx=5)

        tk.Label(frame, text="Recovered Name Base:").grid(row=1, column=0, padx=10, pady=10, sticky='w')
        self.di_output = tk.Entry(frame, width=50)
        self.di_output.insert(0, "recovered_secret")
        self.di_output.grid(row=1, column=1)

        tk.Button(frame, text="Decode Image", width=20, bg="#9C27B0", fg="white", font=("Arial", 10, "bold"),
                  command=lambda: self.run_command(["decode-image", self.di_input.get(), self.di_output.get()])).grid(row=2, column=1, pady=20)


if __name__ == "__main__":
    app = StegGUI()
    app.mainloop()
