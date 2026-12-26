namespace SeriPortOdevi
{
    partial class MainForm
    {
        private System.ComponentModel.IContainer components = null;
        private System.IO.Ports.SerialPort serialPort;
        private System.Windows.Forms.GroupBox connectionGroup;
        private System.Windows.Forms.Label portLabel;
        private System.Windows.Forms.ComboBox portList;
        private System.Windows.Forms.Button refreshButton;
        private System.Windows.Forms.Button connectButton;
        private System.Windows.Forms.GroupBox messageGroup;
        private System.Windows.Forms.Label messageLabel;
        private System.Windows.Forms.TextBox messageBox;
        private System.Windows.Forms.Button sendMessageButton;
        private System.Windows.Forms.GroupBox timeGroup;
        private System.Windows.Forms.Label timeLabel;
        private System.Windows.Forms.DateTimePicker timePicker;
        private System.Windows.Forms.Button nowButton;
        private System.Windows.Forms.Button sendTimeButton;
        private System.Windows.Forms.Label temperatureLabel;
        private System.Windows.Forms.Timer receiveTimer;
        private System.Windows.Forms.Label statusLabel;

        protected override void Dispose(bool disposing)
        {
            if (disposing && components != null)
                components.Dispose();
            base.Dispose(disposing);
        }

        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            this.serialPort = new System.IO.Ports.SerialPort(this.components);
            this.connectionGroup = new System.Windows.Forms.GroupBox();
            this.portLabel = new System.Windows.Forms.Label();
            this.portList = new System.Windows.Forms.ComboBox();
            this.refreshButton = new System.Windows.Forms.Button();
            this.connectButton = new System.Windows.Forms.Button();
            this.messageGroup = new System.Windows.Forms.GroupBox();
            this.messageLabel = new System.Windows.Forms.Label();
            this.messageBox = new System.Windows.Forms.TextBox();
            this.sendMessageButton = new System.Windows.Forms.Button();
            this.timeGroup = new System.Windows.Forms.GroupBox();
            this.timeLabel = new System.Windows.Forms.Label();
            this.timePicker = new System.Windows.Forms.DateTimePicker();
            this.nowButton = new System.Windows.Forms.Button();
            this.sendTimeButton = new System.Windows.Forms.Button();
            this.temperatureLabel = new System.Windows.Forms.Label();
            this.receiveTimer = new System.Windows.Forms.Timer(this.components);
            this.statusLabel = new System.Windows.Forms.Label();
            this.connectionGroup.SuspendLayout();
            this.messageGroup.SuspendLayout();
            this.timeGroup.SuspendLayout();
            this.SuspendLayout();

            this.serialPort.BaudRate = 9600;
            this.serialPort.DataBits = 8;
            this.serialPort.Parity = System.IO.Ports.Parity.None;
            this.serialPort.StopBits = System.IO.Ports.StopBits.One;
            this.serialPort.WriteTimeout = 1000;

            this.connectionGroup.Location = new System.Drawing.Point(16, 14);
            this.connectionGroup.Name = "connectionGroup";
            this.connectionGroup.Size = new System.Drawing.Size(512, 81);
            this.connectionGroup.TabIndex = 0;
            this.connectionGroup.Text = "Seri bağlantı";

            this.portLabel.Location = new System.Drawing.Point(14, 34);
            this.portLabel.Name = "portLabel";
            this.portLabel.Size = new System.Drawing.Size(65, 23);
            this.portLabel.TabIndex = 0;
            this.portLabel.Text = "COM portu";

            this.portList.Location = new System.Drawing.Point(82, 30);
            this.portList.Name = "portList";
            this.portList.Size = new System.Drawing.Size(132, 24);
            this.portList.TabIndex = 1;
            this.portList.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.portList.AccessibleName = "COM portu";

            this.refreshButton.Location = new System.Drawing.Point(226, 28);
            this.refreshButton.Name = "refreshButton";
            this.refreshButton.Size = new System.Drawing.Size(90, 28);
            this.refreshButton.TabIndex = 2;
            this.refreshButton.Text = "Yenile";
            this.refreshButton.Click += new System.EventHandler(this.RefreshClick);

            this.connectButton.Location = new System.Drawing.Point(326, 28);
            this.connectButton.Name = "connectButton";
            this.connectButton.Size = new System.Drawing.Size(165, 28);
            this.connectButton.TabIndex = 3;
            this.connectButton.Text = "Bağlan";
            this.connectButton.Enabled = false;
            this.connectButton.Click += new System.EventHandler(this.ConnectClick);

            this.messageGroup.Location = new System.Drawing.Point(16, 107);
            this.messageGroup.Name = "messageGroup";
            this.messageGroup.Size = new System.Drawing.Size(512, 81);
            this.messageGroup.TabIndex = 1;
            this.messageGroup.Text = "LCD alt satır · Mesaj";

            this.messageLabel.Location = new System.Drawing.Point(14, 34);
            this.messageLabel.Name = "messageLabel";
            this.messageLabel.Size = new System.Drawing.Size(75, 23);
            this.messageLabel.TabIndex = 0;
            this.messageLabel.Text = "Mesaj";

            this.messageBox.Location = new System.Drawing.Point(82, 30);
            this.messageBox.Name = "messageBox";
            this.messageBox.Size = new System.Drawing.Size(234, 24);
            this.messageBox.TabIndex = 1;
            this.messageBox.MaxLength = 16;
            this.messageBox.AccessibleName = "LCD mesajı (en fazla 16 karakter)";

            this.sendMessageButton.Location = new System.Drawing.Point(326, 28);
            this.sendMessageButton.Name = "sendMessageButton";
            this.sendMessageButton.Size = new System.Drawing.Size(165, 28);
            this.sendMessageButton.TabIndex = 2;
            this.sendMessageButton.Text = "Mesaj gönder";
            this.sendMessageButton.Enabled = false;
            this.sendMessageButton.Click += new System.EventHandler(this.SendMessageClick);

            this.timeGroup.Location = new System.Drawing.Point(16, 200);
            this.timeGroup.Name = "timeGroup";
            this.timeGroup.Size = new System.Drawing.Size(512, 81);
            this.timeGroup.TabIndex = 2;
            this.timeGroup.Text = "LCD üst satır · Saat";

            this.timeLabel.Location = new System.Drawing.Point(14, 34);
            this.timeLabel.Name = "timeLabel";
            this.timeLabel.Size = new System.Drawing.Size(65, 23);
            this.timeLabel.TabIndex = 0;
            this.timeLabel.Text = "Saat";

            this.timePicker.Location = new System.Drawing.Point(82, 30);
            this.timePicker.Name = "timePicker";
            this.timePicker.Size = new System.Drawing.Size(110, 24);
            this.timePicker.TabIndex = 1;
            this.timePicker.Format = System.Windows.Forms.DateTimePickerFormat.Custom;
            this.timePicker.CustomFormat = "HH:mm:ss";
            this.timePicker.ShowUpDown = true;
            this.timePicker.AccessibleName = "LCD saati";

            this.nowButton.Location = new System.Drawing.Point(202, 28);
            this.nowButton.Name = "nowButton";
            this.nowButton.Size = new System.Drawing.Size(114, 28);
            this.nowButton.TabIndex = 2;
            this.nowButton.Text = "Şimdiki saat";
            this.nowButton.Click += new System.EventHandler(this.UseNowClick);

            this.sendTimeButton.Location = new System.Drawing.Point(326, 28);
            this.sendTimeButton.Name = "sendTimeButton";
            this.sendTimeButton.Size = new System.Drawing.Size(165, 28);
            this.sendTimeButton.TabIndex = 3;
            this.sendTimeButton.Text = "Saat gönder";
            this.sendTimeButton.Enabled = false;
            this.sendTimeButton.Click += new System.EventHandler(this.SendTimeClick);

            this.temperatureLabel.Location = new System.Drawing.Point(16, 294);
            this.temperatureLabel.Name = "temperatureLabel";
            this.temperatureLabel.Size = new System.Drawing.Size(512, 32);
            this.temperatureLabel.TabIndex = 3;
            this.temperatureLabel.Text = "LM35 Sıcaklığı: —";
            this.temperatureLabel.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;

            this.receiveTimer.Interval = 100;
            this.receiveTimer.Tick += new System.EventHandler(this.ReceiveTimerTick);

            this.statusLabel.Location = new System.Drawing.Point(16, 332);
            this.statusLabel.Name = "statusLabel";
            this.statusLabel.Size = new System.Drawing.Size(512, 54);
            this.statusLabel.TabIndex = 4;
            this.statusLabel.Text = "COM portunu seçip bağlan.";
            this.statusLabel.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.statusLabel.Padding = new System.Windows.Forms.Padding(8);
            this.statusLabel.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;

            this.Controls.Add(this.connectionGroup);
            this.connectionGroup.Controls.Add(this.portLabel);
            this.connectionGroup.Controls.Add(this.portList);
            this.connectionGroup.Controls.Add(this.refreshButton);
            this.connectionGroup.Controls.Add(this.connectButton);
            this.Controls.Add(this.messageGroup);
            this.messageGroup.Controls.Add(this.messageLabel);
            this.messageGroup.Controls.Add(this.messageBox);
            this.messageGroup.Controls.Add(this.sendMessageButton);
            this.Controls.Add(this.timeGroup);
            this.timeGroup.Controls.Add(this.timeLabel);
            this.timeGroup.Controls.Add(this.timePicker);
            this.timeGroup.Controls.Add(this.nowButton);
            this.timeGroup.Controls.Add(this.sendTimeButton);
            this.Controls.Add(this.temperatureLabel);
            this.Controls.Add(this.statusLabel);
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(544, 402);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.MaximizeBox = false;
            this.Name = "MainForm";
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
            this.Text = "Tiva LaunchPad · Seri port";
            this.Load += new System.EventHandler(this.MainFormLoad);
            this.connectionGroup.ResumeLayout(false);
            this.connectionGroup.PerformLayout();
            this.messageGroup.ResumeLayout(false);
            this.messageGroup.PerformLayout();
            this.timeGroup.ResumeLayout(false);
            this.timeGroup.PerformLayout();
            this.ResumeLayout(false);
        }
    }
}
