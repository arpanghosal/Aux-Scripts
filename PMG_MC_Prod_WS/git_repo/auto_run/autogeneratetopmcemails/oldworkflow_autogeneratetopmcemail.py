import sys, os, subprocess, shutil
import requests

def read_spreadsheet_and_write_text(spreadsheet, campaign, general_comments, jira_link, do_only_mc16a=False):

    text = ""

    response = requests.get(spreadsheet+'/export?format=csv')
    assert response.status_code == 200, 'Wrong status code'

    content = response.text.split("\n")
    print(content)
    headers = content[0]

    samples = []

    for sample_line in content[1:]:
        print(sample_line)
        sample_info = sample_line.split(",")
        description = sample_info[0]
        print(description)
        joboptions  = sample_info[1]
        print(joboptions)
        dsid        = joboptions.split(".")[1]
        com_energy  = sample_info[2]
        nev_evgen   = sample_info[3]
        nev_fullsim = sample_info[4]
        nev_fastsim = sample_info[5]
        priority    = sample_info[6]
        outputformat= sample_info[7]
        inputfile   = sample_info[12]
        mctag       = sample_info[13]
        release     = sample_info[14]
        comments    = sample_info[15]
        evgen_tag   = sample_info[16]
        simul_tag   = sample_info[17]
        merge_tag   = sample_info[18]
        digi_tag    = sample_info[19]
        reco_tag    = sample_info[20]
        reco_mertag = sample_info[21]
        atlfast_tag = sample_info[22]
        atlmer_tag  = sample_info[23]
        samples.append([description,joboptions,dsid,com_energy,nev_evgen,nev_fullsim,nev_fastsim,priority,outputformat,inputfile,mctag,release,comments,evgen_tag,simul_tag,merge_tag,digi_tag,reco_tag,reco_mertag,atlfast_tag,atlmer_tag])

    priorities = list(set([sample[7] for sample in samples]))

    text += "*"*20+campaign+"*"*20+"\n"
    text += general_comments
    text += " This is an "+campaign+" request, for which we are requesting "
    if len(priorities)==1:
        text += "priority "+priorities[0]+". "
    else:
        text += "priorities "+"/".join(priorities)+". "
    if campaign == "mc16a":
        if do_only_mc16a:
            text +="\n"
        else:
            text += "Mc16d and mc16e will be requested soon.\n"
    elif campaign == "mc16d":
        text += "Mc16e will be requested soon.\n\n"
        text += "mc16a was requested here: \n"
    elif campaign == "mc16e":
        text += "\n\n"
        text += "mc16a was requested here: \n"
        text += "mc16d was requested here: \n"
    text += "\n"
    text += "Details:\n\n"
    total_events = 0
    gen_types = []
    for sample in samples:
        if sample[2] in sample[0]:
            sample[0] = sample[0].split(sample[2])[0][:-1].rstrip()
        text += sample[2]+", "+sample[0]+", "
        if sample[4]:
            nevents = int(float(sample[4]))
            gentype = "EVGEN-only"
        if sample[5]:
            nevents = int(float(sample[5]))
            gentype = "EVGEN+FullSim"
        if sample[6]:
            nevents = int(float(sample[6]))
            gentype = "EVGEN+FastSim"
        total_events += nevents
        gen_types.append(gentype)
        if nevents >= 1.e6:
            nevents = "{:.2f}M".format(nevents/1.e6)
        else:
            nevents = "{:.0f}k".format(nevents/1.e3)
        text += nevents+", "+gentype
        if len(priorities)>1:
            text += ", priority "+sample[7]
        text += "\n"

    text += "\n"
    input_files = [sample[9] for sample in samples if sample[9]]
    if input_files:
        text += "Input files:\n\n"
        for sample in samples:
            if sample[9]:
                text += sample[2]+": "+sample[9]+"\n"
        text += "\n"

    text += "Handshake: The top conveners signed-off on this request\n\n"
    text += "DSID(s): "+",".join(sample[2] for sample in samples)+"\n"
    text += "Events: "
    if total_events >= 1.e6:
        total_events = "{:.2f}M".format(total_events/1.e6)
    else:
        total_events = "{:.0f}k".format(total_events/1.e3)
    text += total_events+" events\n"
    text += "Priority: "
    if len(priorities)==1:
        text += priorities[0]+"\n"
    else:
        text += "/".join(priorities)+"\n"
    text += "Details: "+campaign+", "+samples[0][10]+", "+samples[0][11]+", "+"/".join(list(set(gen_types)))
    if input_files:
        text +=	", use input TXT"
    else:
        text +=	"\n"
    text += "JIRA: "+jira_link+"\n"
    text += "Spreadsheet: "+spreadsheet+"\n\n"

    return text

if __name__=='__main__':
    spreadsheets = []
    with open("spreadsheets.txt","r") as f:
        for line in f: spreadsheets.append(line.rstrip())
    mc16a_only = False
    if len(spreadsheets)==1: mc16a_only = True
    general_comments = ""
    with open("comments_and_jira.txt","r") as f:
        lines            = f.readlines()
        general_comments = lines[0].rstrip()
        jira_ticket      = lines[1].rstrip()
    email_text = ""
    if mc16a_only:
        email_text += read_spreadsheet_and_write_text(spreadsheets[0], "mc16a", general_comments, jira_ticket, mc16a_only)
    else:
        for spreadsheet,campaign in zip(spreadsheets,["mc16a","mc16d","mc16e"]):
            email_text += read_spreadsheet_and_write_text(spreadsheet, campaign, general_comments, jira_ticket)
    with open("email_draft_"+jira_ticket.split("/")[-1]+".txt","w") as f:
        f.write(email_text)
    print("Done!")
