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
        private readonly StringBuilder receiveLine = new StringBuilder();
        private bool discardLine;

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
                    receiveLine.Length = 0;
                    discardLine = false;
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
            receiveTimer.Enabled = connected;
            if (!connected)
                temperatureLabel.Text = "LM35 Sıcaklığı: —";
            connectButton.Text = connected ? "Bağlantıyı kes" : "Bağlan";
            connectButton.Enabled = connected || portList.Items.Count > 0;
            portList.Enabled = refreshButton.Enabled = !connected;
            sendMessageButton.Enabled = sendTimeButton.Enabled = connected;
        }

        private void ReceiveTimerTick(object sender, EventArgs e)
        {
            try
            {
                foreach (char character in serialPort.ReadExisting())
                {
                    if (character == '\n')
                    {
                        if (!discardLine)
                            ShowTemperature(receiveLine.ToString().TrimEnd('\r'));
                        receiveLine.Length = 0;
                        discardLine = false;
                    }
                    else if (!discardLine)
                    {
                        if (receiveLine.Length < 32)
                            receiveLine.Append(character);
                        else
                            discardLine = true;
                    }
                }
            }
            catch (IOException)
            {
                receiveTimer.Stop();
                temperatureLabel.Text = "LM35 Sıcaklığı: bağlantı kesildi";
                statusLabel.Text = "Seri port okunamadı. COM bağlantısını kapatıp yeniden aç.";
            }
            catch (InvalidOperationException)
            {
                UpdateConnectionControls();
            }
        }

        private void ShowTemperature(string line)
        {
            decimal temperature;
            if (line.StartsWith("T:", StringComparison.Ordinal) &&
                decimal.TryParse(line.Substring(2), NumberStyles.AllowDecimalPoint,
                                 CultureInfo.InvariantCulture, out temperature))
            {
                temperatureLabel.Text = "LM35 Sıcaklığı: " +
                    temperature.ToString("0.0", CultureInfo.CurrentCulture) + " °C";
            }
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
