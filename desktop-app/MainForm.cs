using System;
using System.Drawing;
using System.Globalization;
using System.IO.Ports;
using System.Text;
using System.Windows.Forms;

namespace Tm4cUart
{
    public partial class MainForm : Form
    {
        SerialPort port = new SerialPort();

        ComboBox cmbPort, cmbBaud;
        Button   btnYenile, btnBaglan, btnVeriGonder, btnSaatGonder, btnSimdi;
        TextBox  txtVeri, txtSaat, txtLog;
        Label    lblSicaklik;                 // YENİ: sıcaklık göstergesi
        string   gelenTampon = "";            // YENİ: parça parça gelen veriyi biriktirir

        public MainForm()
        {
            InitializeComponent();
            ArayuzOlustur();
            PortlariListele();

            port.DataReceived += Port_DataReceived;
            this.FormClosing  += delegate { if (port.IsOpen) port.Close(); };
        }

        /* ===================== ARAYÜZ ===================== */
        void ArayuzOlustur()
        {
            this.Text = "TM4C UART - Saat / Veri / Sıcaklık";
            this.ClientSize = new Size(430, 330);
            this.FormBorderStyle = FormBorderStyle.FixedSingle;
            this.MaximizeBox = false;

            // --- Port ---
            Etiket("COM Port:", 12, 15);
            cmbPort = new ComboBox { Location = new Point(90, 12), Width = 110, DropDownStyle = ComboBoxStyle.DropDownList };
            btnYenile = new Button { Text = "Yenile", Location = new Point(210, 11), Width = 70 };
            btnYenile.Click += delegate { PortlariListele(); };

            // --- Baud ---
            Etiket("Baud:", 12, 47);
            cmbBaud = new ComboBox { Location = new Point(90, 44), Width = 110 };
            cmbBaud.Items.AddRange(new object[] { "4800", "9600", "19200", "38400", "57600", "115200" });
            cmbBaud.Text = "9600";

            btnBaglan = new Button { Text = "Bağlan", Location = new Point(290, 11), Width = 120, Height = 56 };
            btnBaglan.Click += BtnBaglan_Click;

            // --- Gönderilecek veri ---
            Etiket("Veri (max 16):", 12, 90);
            txtVeri = new TextBox { Location = new Point(110, 87), Width = 170, MaxLength = 16 };
            btnVeriGonder = new Button { Text = "Veriyi Gönder", Location = new Point(290, 85), Width = 120 };
            btnVeriGonder.Click += BtnVeriGonder_Click;

            // --- Gönderilecek saat ---
            Etiket("Saat (SS:DD:ss):", 12, 125);
            txtSaat = new TextBox { Location = new Point(110, 122), Width = 100, Text = DateTime.Now.ToString("HH:mm:ss") };
            btnSimdi = new Button { Text = "Şimdi", Location = new Point(215, 121), Width = 65 };
            btnSimdi.Click += delegate { txtSaat.Text = DateTime.Now.ToString("HH:mm:ss"); };
            btnSaatGonder = new Button { Text = "Saati Gönder", Location = new Point(290, 120), Width = 120 };
            btnSaatGonder.Click += BtnSaatGonder_Click;

            // --- Log ---
            Etiket("Log:", 12, 160);
            txtLog = new TextBox
            {
                Location = new Point(12, 178), Size = new Size(398, 140),
                Multiline = true, ScrollBars = ScrollBars.Vertical, ReadOnly = true,
                Font = new Font("Consolas", 9)
            };

            // --- YENİ: Sıcaklık ---
            lblSicaklik = new Label
            {
                Text = "Sıcaklık: --",
                Location = new Point(270, 158),
                AutoSize = true,
                Font = new Font(this.Font, FontStyle.Bold)
            };

            this.Controls.AddRange(new Control[] {
                cmbPort, btnYenile, cmbBaud, btnBaglan,
                txtVeri, btnVeriGonder, txtSaat, btnSimdi, btnSaatGonder, txtLog,
                lblSicaklik                                   // YENİ
            });

            GonderButonlari(false);
        }

        void Etiket(string yazi, int x, int y)
        {
            this.Controls.Add(new Label { Text = yazi, Location = new Point(x, y), AutoSize = true });
        }

        void GonderButonlari(bool aktif)
        {
            btnVeriGonder.Enabled = aktif;
            btnSaatGonder.Enabled = aktif;
            cmbPort.Enabled = !aktif;
            cmbBaud.Enabled = !aktif;
            btnYenile.Enabled = !aktif;
        }

        void PortlariListele()
        {
            cmbPort.Items.Clear();
            cmbPort.Items.AddRange(SerialPort.GetPortNames());
            if (cmbPort.Items.Count > 0) cmbPort.SelectedIndex = 0;
        }

        /* ===================== BAĞLANTI ===================== */
        void BtnBaglan_Click(object sender, EventArgs e)
        {
            if (port.IsOpen)
            {
                port.Close();
                btnBaglan.Text = "Bağlan";
                GonderButonlari(false);
                lblSicaklik.Text = "Sıcaklık: --";        // YENİ
                gelenTampon = "";                         // YENİ
                Log("Bağlantı kapatıldı.");
                return;
            }

            int baud;
            if (cmbPort.SelectedItem == null) { MessageBox.Show("COM port seçin."); return; }
            if (!int.TryParse(cmbBaud.Text, out baud)) { MessageBox.Show("Geçersiz baud değeri."); return; }

            try
            {
                port.PortName = cmbPort.SelectedItem.ToString();
                port.BaudRate = baud;
                port.DataBits = 8;
                port.Parity   = Parity.None;
                port.StopBits = StopBits.One;
                port.Encoding = Encoding.ASCII;
                port.Open();

                btnBaglan.Text = "Bağlantıyı Kes";
                GonderButonlari(true);
                Log("Bağlandı: " + port.PortName + " @ " + baud);
            }
            catch (Exception ex)
            {
                MessageBox.Show("Port açılamadı:\n" + ex.Message);
            }
        }

        /* ===================== GÖNDERME ===================== */
        void BtnVeriGonder_Click(object sender, EventArgs e)
        {
            string metin = TurkceKarakterDuzelt(txtVeri.Text);
            if (metin.Length > 16) metin = metin.Substring(0, 16);

            Gonder("V" + metin + "\n");
        }

        void BtnSaatGonder_Click(object sender, EventArgs e)
        {
            DateTime t;
            if (!DateTime.TryParseExact(txtSaat.Text.Trim(), "HH:mm:ss",
                    CultureInfo.InvariantCulture, DateTimeStyles.None, out t))
            {
                MessageBox.Show("Saat formatı SS:DD:ss olmalı. Örn: 14:25:00");
                return;
            }
            Gonder("S" + t.ToString("HH:mm:ss") + "\n");
        }

        void Gonder(string paket)
        {
            if (!port.IsOpen) { MessageBox.Show("Önce bağlanın."); return; }
            try
            {
                port.Write(paket);
                Log("> " + paket.TrimEnd('\n'));
            }
            catch (Exception ex)
            {
                MessageBox.Show("Gönderme hatası: " + ex.Message);
            }
        }

        /* ===================== ALMA ===================== */
        void Port_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            string gelen = port.ReadExisting();
            this.BeginInvoke(new Action(delegate { GelenIsle(gelen); }));   // YENİ
        }

        // YENİ: Gelen veriyi satır satır ayırır.
        // "T25" gibi satırlar sıcaklıktır, diğerleri (OK, ERR, HAZIR) log'a yazılır.
        void GelenIsle(string gelen)
        {
            gelenTampon += gelen;

            int idx;
            while ((idx = gelenTampon.IndexOf('\n')) >= 0)
            {
                string satir = gelenTampon.Substring(0, idx).Trim('\r');
                gelenTampon  = gelenTampon.Substring(idx + 1);

                if (satir.StartsWith("T"))
                    lblSicaklik.Text = "Sıcaklık: " + satir.Substring(1) + " °C";
                else if (satir.Length > 0)
                    Log("< " + satir);
            }
        }

        void Log(string s)
        {
            txtLog.AppendText(s + "\r\n");
        }

        // HD44780 LCD Türkçe karakter gösteremez -> ASCII karşılığına çevir
        string TurkceKarakterDuzelt(string s)
        {
            return s.Replace('ç','c').Replace('Ç','C').Replace('ğ','g').Replace('Ğ','G')
                    .Replace('ı','i').Replace('İ','I').Replace('ö','o').Replace('Ö','O')
                    .Replace('ş','s').Replace('Ş','S').Replace('ü','u').Replace('Ü','U');
        }
    }
}
