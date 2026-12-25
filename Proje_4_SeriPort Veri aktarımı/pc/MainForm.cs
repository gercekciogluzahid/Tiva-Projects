using System;
using System.Globalization;
using System.IO;
using System.IO.Ports;
using System.Text;
using System.Windows.Forms;

namespace SeriPortOdevi
{
    public partial class MainForm : Form
    {
        public MainForm()
        {
            InitializeComponent();
        }

        private void MainFormLoad(object sender, EventArgs e)
        {
            timePicker.Value = DateTime.Now;
            RefreshPorts();
        }

        private void RefreshClick(object sender, EventArgs e)
        {
            RefreshPorts();
        }

        private void RefreshPorts()
        {
            string previousPort = portList.SelectedItem as string;
            string[] ports = SerialPort.GetPortNames();
            Array.Sort(ports, StringComparer.OrdinalIgnoreCase);
            portList.Items.Clear();
            portList.Items.AddRange(ports);
            if (previousPort != null && portList.Items.Contains(previousPort))
                portList.SelectedItem = previousPort;
            else if (ports.Length > 0)
                portList.SelectedIndex = 0;

            statusLabel.Text = ports.Length > 0
                ? "LaunchPad'in COM portunu seçip bağlan."
                : "COM portu bulunamadı. DEBUG USB bağlantısını kontrol et.";
            UpdateConnectionControls();
        }

        private void ConnectClick(object sender, EventArgs e)
        {
            try
            {
                if (serialPort.IsOpen)
                {
                    serialPort.Close();
                    statusLabel.Text = "Bağlantı kapandı.";
                }
                else if (portList.SelectedItem is string)
                {
                    serialPort.PortName = (string)portList.SelectedItem;
                    serialPort.Open();
                    statusLabel.Text = serialPort.PortName + " bağlandı · 9600 baud";
                }
            }
            catch (IOException ex)
            {
                statusLabel.Text = ex.Message;
            }
            catch (UnauthorizedAccessException)
            {
                statusLabel.Text = "COM portuna erişilemedi. Portu kullanan diğer uygulamaları kapat.";
            }
            catch (InvalidOperationException ex)
            {
                statusLabel.Text = ex.Message;
            }
            UpdateConnectionControls();
        }

        private void UpdateConnectionControls()
        {
            bool connected = serialPort.IsOpen;
            connectButton.Text = connected ? "Bağlantıyı kes" : "Bağlan";
            connectButton.Enabled = connected || portList.Items.Count > 0;
            portList.Enabled = refreshButton.Enabled = !connected;
            sendMessageButton.Enabled = sendTimeButton.Enabled = connected;
        }

        private void UseNowClick(object sender, EventArgs e)
        {
            timePicker.Value = DateTime.Now;
        }

        private void SendTimeClick(object sender, EventArgs e)
        {
            string time = timePicker.Value.ToString("HH':'mm':'ss", CultureInfo.InvariantCulture);
            Send("#" + time, "Saat seri porta yazıldı · " + time);
        }

        private void SendMessageClick(object sender, EventArgs e)
        {
            if (string.IsNullOrWhiteSpace(messageBox.Text))
            {
                statusLabel.Text = "LCD'ye göndermek için bir mesaj yaz.";
                return;
            }

            const string turkish = "çğıöşüÇĞİÖŞÜ";
            const string ascii = "cgiosuCGIOSU";
            var message = new StringBuilder();
            foreach (char character in messageBox.Text)
            {
                int index = turkish.IndexOf(character);
                char lcdCharacter = index >= 0 ? ascii[index] : character;
                if (lcdCharacter < ' ' || lcdCharacter > '~' || lcdCharacter == '*' || lcdCharacter == '#')
                {
                    statusLabel.Text = "Latin harfleri, rakam ve noktalama kullan. * ve # paket işaretleridir.";
                    return;
                }
                message.Append(lcdCharacter);
            }
            Send("*" + message, "Mesaj seri porta yazıldı.");
        }

        private void Send(string packet, string confirmation)
        {
            try
            {
                serialPort.Write(packet + "\n");
                statusLabel.Text = confirmation;
            }
            catch (TimeoutException)
            {
                statusLabel.Text = "Seri porta yazma zaman aşımına uğradı.";
            }
            catch (IOException ex)
            {
                statusLabel.Text = ex.Message;
            }
            catch (InvalidOperationException ex)
            {
                statusLabel.Text = ex.Message;
            }
            UpdateConnectionControls();
        }
    }
}
