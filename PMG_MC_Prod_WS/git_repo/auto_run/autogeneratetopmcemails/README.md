## Generate an automatic email draft to review and submit TopMC requests

1. Edit `spreadsheets.txt`
    * list one spreadsheet per line
    * list either only mc16a OR mc16a/d/e (in the correct order)
    * make sure the link ends with the spreadsheet key and no forward slash
    * see the default file for an example
1. Edit `comments_and_jira.txt`
    * write the common description of the request on the first line
    * put a link to the JIRA ticket on the second line
    * see the default file for an example
1. Run the automatic script
    * `python3 autogeneratetopmcemail.py`
    * if the request is in the old workflow, the spreadsheet format is different: run `python3 oldworkflow_autogeneratetopmcemail.py` instead
    * you may need to install the `requests` package: `pip3 install requests --user`
1. ... and you're done!
    * have a look at `email_draft_ATLMCPROD-XXXX.txt`
    * _carefully review it before sending the email!_
    * open an Issue if a bug is found or a new feature is needed
