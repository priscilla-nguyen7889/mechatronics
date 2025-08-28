using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.IO.Ports;
using System.Threading;
using System.Net;
using System.Net.Mail;

namespace ArduinoSerialController
{//https://www.c-sharpcorner.com/blogs/send-email-using-gmail-smtp, Kevin's lectture
   
    public partial class Form1 : Form
    {
        static string smtpAddress = "smtp.gmail.com";
        static int portNumber = 587;
        static bool enableSSL = true;
        static string emailFromAddress = "jimmywaterjones@gmail.com"; //Sender Email Address  
        static string password = "watertest"; //Sender Password  
        static string emailToAddress = "jimmywaterjones@gmail.com"; //Receiver Email Address  
        static string subject = "Alarm FLOOD";
        static string body = "FLOOD is happening in St John River - Please avoid this area.";

        static bool blnCanSendEmail = true;

        // Serial port vars
        static SerialPort _serialPort;
        string strSerialRead = null;
        public Form1()
        {
            InitializeComponent();
        }


        private void Form1_Load(object sender, EventArgs e)
        {

            // Initialize the serial port connection
            _serialPort = new SerialPort();
            _serialPort.PortName = "COM3";//Set your board COM
            _serialPort.BaudRate = 9600;
            _serialPort.Close();
            _serialPort.Open();
        }

        private void tmrRead_Tick(object sender, EventArgs e)
        {
            _serialPort.Close();
            _serialPort.Open();
            strSerialRead = _serialPort.ReadLine();
        
            // Put the serial text in a label so we can see it
            lblText.Text = strSerialRead;

            int intWaterLevel = Convert.ToInt32(strSerialRead);
            if (intWaterLevel > 630)//water level at the dangerous zone
            {
                SendEmail();
                tmrEmailFlood.Enabled = true;
                //_serialPort.Close();
            }


        }
        public static void SendEmail()
            {
                using (MailMessage mail = new MailMessage())
                {
                    mail.From = new MailAddress(emailFromAddress);
                    mail.To.Add(emailToAddress);
                    mail.Subject = subject;
                    mail.Body = body;
                    mail.IsBodyHtml = true;
                    //mail.Attachments.Add(new Attachment("D:\\TestFile.txt"));//--Uncomment this to send any attachment  
                    using (SmtpClient smtp = new SmtpClient(smtpAddress, portNumber))
                    {
                        smtp.Credentials = new NetworkCredential(emailFromAddress, password);
                        smtp.EnableSsl = enableSSL;
                        smtp.Send(mail);
                    }
                }
            blnCanSendEmail = false;
          
        }

        private void tmrEmailFlood_Tick(object sender, EventArgs e)
        {
            blnCanSendEmail = true;
        }
    }
}
